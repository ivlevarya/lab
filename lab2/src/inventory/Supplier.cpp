#include "Supplier.h"
#include "errors/Require.h"

namespace workshop
{
int Supplier::arrivalDay(int orderDay) const
{
    require(orderDay >= 1 && orderDay <= 1000000 && leadDays >= 0 && leadDays <= 365);
    return orderDay + leadDays;
}

void Supplier::accept(int amount) const
{
    require(!name.empty() && !phone.empty() && minimumOrder >= 0 && amount >= minimumOrder);
}
} // namespace workshop
