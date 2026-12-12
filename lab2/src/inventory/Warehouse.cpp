#include "Warehouse.h"
#include "ReservationState.h"
#include "errors/Require.h"
#include "errors/StockError.h"

namespace workshop
{
void Warehouse::add(const Bin &bin)
{
    bin.part.validate();
    require(bin.onHand >= 0 && bin.onHand <= 10000 && bin.reserved == 0 && bin.minimum >= 0);
    require(bins.emplace(bin.part.sku, bin).second);
}

Bin &Warehouse::find(const std::string &sku)
{
    auto found = bins.find(sku);
    if (found == bins.end())
        throw StockError();
    return found->second;
}

void Warehouse::receive(const Delivery &delivery)
{
    delivery.validate();
    auto &bin = find(delivery.line.part.sku);
    bin.receive(delivery.line.quantity);
}

int Warehouse::reserve(const StockRequest &request)
{
    auto &bin = find(request.sku);
    const int amount = request.estimate(bin.part);
    auto &lines = reservations[request.order];
    for (const auto &line : lines)
        if (line.state == ReservationState::Held && line.request.sameItem(request))
            throw StockError();
    bin.hold(request.quantity);
    lines.push_back({request});
    return amount;
}

void Warehouse::close(int order, bool use)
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

std::vector<std::string> Warehouse::reorderList() const
{
    std::vector<std::string> skus;
    for (const auto &entry : bins)
        if (entry.second.needsMore())
            skus.push_back(entry.first);
    return skus;
}
} // namespace workshop
