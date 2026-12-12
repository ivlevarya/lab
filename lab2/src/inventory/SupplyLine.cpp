#include "SupplyLine.h"
#include "errors/Require.h"

namespace workshop
{
int SupplyLine::total() const
{
    part.validate();
    require(quantity > 0 && quantity <= 1000 && unitCost > 0 && unitCost <= part.price);
    return quantity * unitCost;
}

void SupplyLine::setQuantity(int newQuantity)
{
    require(newQuantity > 0 && newQuantity <= 1000);
    quantity = newQuantity;
}
} // namespace workshop
