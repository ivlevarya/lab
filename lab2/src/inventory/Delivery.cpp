#include "Delivery.h"
#include "errors/Require.h"

namespace workshop
{
bool Delivery::late() const
{
    return arrivedDay > supplier.arrivalDay(orderedDay);
}

void Delivery::validate() const
{
    require(arrivedDay >= orderedDay);
    supplier.accept(line.total());
}
} // namespace workshop
