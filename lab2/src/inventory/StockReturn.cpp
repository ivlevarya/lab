#include "StockReturn.h"
#include "errors/Require.h"

namespace workshop
{
void StockReturn::putBack(Bin &bin) const
{
    require(!reason.empty() && bin.part.sku == part.sku);
    bin.receive(quantity);
}

int StockReturn::credit() const
{
    part.validate();
    require(quantity > 0 && quantity <= 1000);
    return quantity * part.price;
}
} // namespace workshop
