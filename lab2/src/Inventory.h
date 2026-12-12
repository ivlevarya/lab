#pragma once
#include "Vehicle.h"
#include <map>

namespace workshop
{
struct Part
{
    std::string sku, name, model;
    int price{};

    void validate() const
    {
        require(!sku.empty() && !name.empty() && !model.empty() && price > 0 && price <= 1000000);
    }
    void checkFit(const Car &car) const
    {
        if (model != "*" && model != car.model)
            throw CompatibilityError();
    }
};

struct Bin
{
    Part part;
    int onHand{}, reserved{}, minimum{};

    void receive(int quantity)
    {
        require(quantity > 0 && quantity <= 10000 - onHand);
        onHand += quantity;
    }
    void hold(int quantity)
    {
        require(quantity > 0);
        if (quantity > onHand - reserved)
            throw StockError();
        reserved += quantity;
    }
    void release(int quantity)
    {
        require(quantity > 0 && quantity <= reserved);
        reserved -= quantity;
    }
    void use(int quantity)
    {
        release(quantity);
        onHand -= quantity;
    }
    bool needsMore() const
    {
        return onHand - reserved < minimum;
    }
};

struct Supplier
{
    std::string name, phone;
    int leadDays{}, minimumOrder{};

    int arrivalDay(int orderDay) const
    {
        require(orderDay >= 1 && orderDay <= 1000000 && leadDays >= 0 && leadDays <= 365);
        return orderDay + leadDays;
    }
    void accept(int amount) const
    {
        require(!name.empty() && !phone.empty() && minimumOrder >= 0 && amount >= minimumOrder);
    }
};

struct SupplyLine
{
    Part part;
    int quantity{}, unitCost{};

    int total() const
    {
        part.validate();
        require(quantity > 0 && quantity <= 1000 && unitCost > 0 && unitCost <= part.price);
        return quantity * unitCost;
    }
    void setQuantity(int newQuantity)
    {
        require(newQuantity > 0 && newQuantity <= 1000);
        quantity = newQuantity;
    }
};

struct Delivery
{
    Supplier supplier;
    SupplyLine line;
    int orderedDay{}, arrivedDay{};

    bool late() const
    {
        return arrivedDay > supplier.arrivalDay(orderedDay);
    }
    void validate() const
    {
        require(arrivedDay >= orderedDay);
        supplier.accept(line.total());
    }
};

struct StockRequest
{
    Car car;
    std::string sku;
    int order{}, quantity{};

    int estimate(const Part &part) const
    {
        part.validate();
        require(order > 0 && sku == part.sku && quantity > 0 && quantity <= 100);
        part.checkFit(car);
        return quantity * part.price;
    }
    bool sameItem(const StockRequest &other) const
    {
        return order == other.order && sku == other.sku && car.plate == other.car.plate;
    }
};

enum class ReservationState
{
    Held,
    Released,
    Used
};

struct Reservation
{
    StockRequest request;
    int amount{};
    ReservationState state = ReservationState::Held;

    void check(const Bin &bin) const
    {
        if (state != ReservationState::Held || bin.part.sku != request.sku)
            throw StockError();
    }
    void cancel(Bin &bin)
    {
        check(bin);
        bin.release(request.quantity);
        state = ReservationState::Released;
    }
    void consume(Bin &bin)
    {
        check(bin);
        bin.use(request.quantity);
        state = ReservationState::Used;
    }
};

struct StockReturn
{
    Part part;
    int quantity{};
    std::string reason;

    void putBack(Bin &bin) const
    {
        require(!reason.empty() && bin.part.sku == part.sku);
        bin.receive(quantity);
    }
    int credit() const
    {
        part.validate();
        require(quantity > 0 && quantity <= 1000);
        return quantity * part.price;
    }
};

struct InventoryAudit
{
    std::string sku;
    int counted{}, day{};

    int discrepancy(const Bin &bin) const
    {
        require(sku == bin.part.sku && day > 0 && counted >= bin.reserved && counted <= 10000);
        return counted - bin.onHand;
    }
    void reconcile(Bin &bin) const
    {
        bin.onHand += discrepancy(bin);
    }
};

class Warehouse
{
    std::map<std::string, Bin> bins;
    std::map<int, std::vector<Reservation>> reservations;
    int deliveryCount = 0;

  public:
    void add(const Bin &bin)
    {
        bin.part.validate();
        require(bin.onHand >= 0 && bin.onHand <= 10000 && bin.reserved == 0 && bin.minimum >= 0);
        require(bins.emplace(bin.part.sku, bin).second);
    }
    Bin &find(const std::string &sku)
    {
        auto found = bins.find(sku);
        if (found == bins.end())
            throw StockError();
        return found->second;
    }
    void receive(const Delivery &delivery)
    {
        delivery.validate();
        auto &bin = find(delivery.line.part.sku);
        bin.receive(delivery.line.quantity);
        ++deliveryCount;
    }
    int reserve(const StockRequest &request)
    {
        auto &bin = find(request.sku);
        const int amount = request.estimate(bin.part);
        auto &lines = reservations[request.order];
        for (const auto &line : lines)
            if (line.state == ReservationState::Held && line.request.sameItem(request))
                throw StockError();
        bin.hold(request.quantity);
        lines.push_back({request, amount});
        return amount;
    }
    void close(int order, bool use)
    {
        auto found = reservations.find(order);
        if (found == reservations.end())
            return;
        for (auto &line : found->second)
        {
            auto &bin = find(line.request.sku);
            if (use)
                line.consume(bin);
            else
                line.cancel(bin);
        }
        reservations.erase(found);
    }
    std::vector<std::string> reorderList() const
    {
        std::vector<std::string> skus;
        for (const auto &entry : bins)
            if (entry.second.needsMore())
                skus.push_back(entry.first);
        return skus;
    }
};
} // namespace workshop
