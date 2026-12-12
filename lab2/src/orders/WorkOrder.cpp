#include "WorkOrder.h"
#include "errors/BookingError.h"
#include "errors/OrderError.h"
#include "errors/Require.h"
#include "inventory/StockRequest.h"
#include <utility>

namespace workshop
{
WorkOrder::WorkOrder(int id, const Intake &intake, const Slot &slot)
    : id(id), intake(intake), slot(slot)
{
}

void WorkOrder::expect(OrderState expected) const
{
    if (state != expected)
        throw OrderError();
}

void WorkOrder::quote(const Service &service, const LaborRate &rate)
{
    expect(OrderState::Draft);
    estimate.add(service.quote(rate, intake.inspection));
}

int WorkOrder::requestPart(Warehouse &stock, const std::string &sku, int quantity)
{
    expect(OrderState::Draft);
    StockRequest request{intake.car, sku, id, quantity};
    auto updated = estimate;
    updated.addParts(request.estimate(stock.find(sku).part));
    int amount = stock.reserve(request);
    estimate = std::move(updated);
    return amount;
}

void WorkOrder::approve()
{
    expect(OrderState::Draft);
    require(estimate.hours() > 0 && estimate.hours() <= slot.end - slot.start);
    intake.customer.approve(estimate.total());
    state = OrderState::Approved;
}

void WorkOrder::start(Bay &bay, Shift shift, int day)
{
    expect(OrderState::Approved);
    if (day != slot.day || !shift.covers(slot))
        throw BookingError();
    estimate.assign(shift.worker);
    bay.occupy(intake.weight, day);
    state = OrderState::Repairing;
}

void WorkOrder::finish(const RepairReport &report, Bay &bay, Warehouse &stock)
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

void WorkOrder::pay(int amount, int day, PaymentMethod method)
{
    expect(OrderState::Completed);
    invoice->pay({id, amount, day, method});
}

Warranty WorkOrder::release()
{
    expect(OrderState::Completed);
    const int day = invoice->settlementDay();
    state = OrderState::Released;
    return {serviceRecord->car, id, day, 30, 1000};
}

void WorkOrder::cancel(Calendar &calendar, Warehouse &stock, int today)
{
    if (state != OrderState::Draft && state != OrderState::Approved)
        throw OrderError();
    for (auto &visit : calendar.visits)
        if (!visit.cancelled && visit.car.plate == intake.car.plate && visit.slot.overlaps(slot))
            visit.cancel(today);
    stock.close(id, false);
    state = OrderState::Cancelled;
}

int WorkOrder::number() const
{
    return id;
}

OrderState WorkOrder::status() const
{
    return state;
}

const Car &WorkOrder::car() const
{
    return intake.car;
}

const Slot &WorkOrder::booking() const
{
    return slot;
}

int WorkOrder::total() const
{
    return estimate.total();
}

int WorkOrder::balance() const
{
    return invoice ? invoice->balance() : estimate.total();
}

bool WorkOrder::completedOn(int day) const
{
    return serviceRecord && serviceRecord->day == day;
}

const Invoice *WorkOrder::billing() const
{
    return invoice.get();
}
} // namespace workshop
