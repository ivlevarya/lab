#include "Bin.h"
#include "errors/Require.h"
#include "errors/StockError.h"

namespace workshop
{
void Bin::receive(int quantity)
{
    require(quantity > 0 && quantity <= 10000 - onHand);
    onHand += quantity;
}

void Bin::hold(int quantity)
{
    require(quantity > 0);
    if (quantity > onHand - reserved)
        throw StockError();
    reserved += quantity;
}

void Bin::release(int quantity)
{
    require(quantity > 0 && quantity <= reserved);
    reserved -= quantity;
}

void Bin::use(int quantity)
{
    release(quantity);
    onHand -= quantity;
}

bool Bin::needsMore() const
{
    return onHand - reserved < minimum;
}
} // namespace workshop
