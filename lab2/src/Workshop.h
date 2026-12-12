#pragma once
#include "Billing.h"
#include "Inventory.h"
#include <memory>
#include <utility>

namespace workshop
{
enum class OrderState
{
    Draft,
    Approved,
    Repairing,
    Completed,
    Released,
    Cancelled
};

struct Intake
{
    Customer customer;
    Car car;
    Inspection inspection;
    int weight{};
    std::string complaint;

    void validate() const
    {
        customer.validate();
        require(!car.plate.empty() && !car.model.empty() && car.km >= 0 && car.km <= 10000000 &&
                car.year >= 1886 && car.year <= 2100 && weight > 0 && !complaint.empty());
    }
    Appointment visit(const Slot &slot, const Bay &bay) const
    {
        validate();
        return {car, slot, bay.number};
    }
};

struct RepairReport
{
    Inspection inspection;
    int mileage{}, day{};
    std::string notes;

    void validate(const Intake &intake, const Slot &slot) const
    {
        require(day >= slot.day && !notes.empty() && mileage <= 10000000);
        if (mileage < intake.car.km)
            throw MileageError();
        inspection.allowTrip();
    }
    ServiceRecord record(Car car, int cost) const
    {
        car.driveTo(mileage);
        return {car, day, cost, notes};
    }
};

class WorkOrder
{
    int id{};
    Intake intake;
    Slot slot;
    Estimate estimate;
    OrderState state = OrderState::Draft;
    std::unique_ptr<Invoice> invoice;
    std::unique_ptr<ServiceRecord> serviceRecord;

  public:
    WorkOrder(int id, const Intake &intake, const Slot &slot) : id(id), intake(intake), slot(slot)
    {
    }
    void expect(OrderState expected) const
    {
        if (state != expected)
            throw OrderError();
    }
    void quote(const Service &service, const LaborRate &rate)
    {
        expect(OrderState::Draft);
        estimate.add(service.quote(rate, intake.inspection));
    }
    int requestPart(Warehouse &stock, const std::string &sku, int quantity)
    {
        expect(OrderState::Draft);
        StockRequest request{intake.car, sku, id, quantity};
        auto updated = estimate;
        updated.addParts(request.estimate(stock.find(sku).part));
        int amount = stock.reserve(request);
        estimate = std::move(updated);
        return amount;
    }
    void approve()
    {
        expect(OrderState::Draft);
        require(estimate.hours() > 0 && estimate.hours() <= slot.end - slot.start);
        intake.customer.approve(estimate.total());
        state = OrderState::Approved;
    }
    void start(Bay &bay, Shift shift, int day)
    {
        expect(OrderState::Approved);
        if (day != slot.day || !shift.covers(slot))
            throw BookingError();
        estimate.assign(shift.worker);
        bay.occupy(intake.weight, day);
        state = OrderState::Repairing;
    }
    void finish(const RepairReport &report, Bay &bay, Warehouse &stock)
    {
        expect(OrderState::Repairing);
        report.validate(intake, slot);
        auto receipt = std::make_unique<Invoice>(id, estimate.total(), report.day);
        auto entry = std::make_unique<ServiceRecord>(report.record(intake.car, estimate.total()));
        stock.close(id, true);
        bay.freeBay();
        invoice = std::move(receipt);
        serviceRecord = std::move(entry);
        state = OrderState::Completed;
    }
    void pay(int amount, int day, PaymentMethod method)
    {
        expect(OrderState::Completed);
        invoice->pay({id, amount, day, method});
    }
    Warranty release()
    {
        expect(OrderState::Completed);
        const int day = invoice->settlementDay();
        state = OrderState::Released;
        return {serviceRecord->car, id, day, 30, 1000};
    }
    void cancel(Calendar &calendar, Warehouse &stock, int today)
    {
        if (state != OrderState::Draft && state != OrderState::Approved)
            throw OrderError();
        for (auto &visit : calendar.visits)
            if (!visit.cancelled && visit.car.plate == intake.car.plate &&
                visit.slot.overlaps(slot))
                visit.cancel(today);
        stock.close(id, false);
        state = OrderState::Cancelled;
    }

    int number() const
    {
        return id;
    }
    OrderState status() const
    {
        return state;
    }
    const Car &car() const
    {
        return intake.car;
    }
    const Slot &booking() const
    {
        return slot;
    }
    int total() const
    {
        return estimate.total();
    }
    int balance() const
    {
        return invoice ? invoice->balance() : estimate.total();
    }
    bool completedOn(int day) const
    {
        return serviceRecord && serviceRecord->day == day;
    }
    const Invoice *billing() const
    {
        return invoice.get();
    }
};

struct DayReport
{
    int day{}, bookedHours{}, completed{};
    long long cash{}, card{};

    void summarize(const WorkOrder &order)
    {
        const auto *invoice = order.billing();
        if (invoice)
        {
            cash += invoice->received(day, PaymentMethod::Cash);
            card += invoice->received(day, PaymentMethod::Card);
            if (order.completedOn(day))
                ++completed;
        }
    }
    long long income() const
    {
        return cash + card;
    }
};

class Workshop
{
    std::map<int, WorkOrder> orders;
    int nextId = 1;
    Calendar calendar{8, 19, {}};
    Bay bay{1, {3500, 1, 365}};
    Mechanic mechanic{"Алекс", 3, 1000};
    const int breakHour = 13;

  public:
    Warehouse stock;
    LaborRate rate{1000, 1600, 25};

    int book(const Intake &intake, const Slot &slot)
    {
        require(nextId <= 1000000 && slot.day <= 1000000);
        slot.validate();
        const Shift shift{mechanic, {slot.day, calendar.opens, calendar.closes}, breakHour};
        if (!shift.covers(slot) || calendar.load(slot.day) + slot.end - slot.start > 8)
            throw BookingError();
        calendar.book(intake.visit(slot, bay));
        orders.emplace(nextId, WorkOrder{nextId, intake, slot});
        return nextId++;
    }
    WorkOrder &find(int id)
    {
        const auto found = orders.find(id);
        if (found == orders.end())
            throw OrderError();
        return found->second;
    }
    void start(int id, int day)
    {
        auto &order = find(id);
        order.start(bay, {mechanic, {day, calendar.opens, calendar.closes}, breakHour}, day);
    }
    void finish(int id, const RepairReport &report)
    {
        find(id).finish(report, bay, stock);
    }
    void cancel(int id, int day)
    {
        find(id).cancel(calendar, stock, day);
    }
    void maintainLift(int day)
    {
        if (bay.busy)
            throw EquipmentError();
        bay.lift.inspect(day);
    }
    DayReport report(int day) const
    {
        require(day > 0);
        DayReport report{day, calendar.load(day), 0, 0, 0};
        for (const auto &entry : orders)
            report.summarize(entry.second);
        return report;
    }
    std::vector<int> ordersFor(const std::string &plate) const
    {
        std::vector<int> ids;
        for (const auto &entry : orders)
            if (entry.second.car().plate == plate)
                ids.push_back(entry.first);
        return ids;
    }
};
} // namespace workshop
