#include "StockRequest.h"
#include "errors/Require.h"

namespace workshop
{
int StockRequest::estimate(const Part &part) const
{
    part.validate();
    require(order > 0 && sku == part.sku && quantity > 0 && quantity <= 100);
    part.checkFit(car);
    return quantity * part.price;
}

bool StockRequest::sameItem(const StockRequest &other) const
{
    return order == other.order && sku == other.sku && car.plate == other.car.plate;
}
} // namespace workshop
