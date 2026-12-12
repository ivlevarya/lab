#include "Lift.h"
#include "errors/Require.h"

namespace workshop
{
bool Lift::ready(int weight, int day) const
{
    return weight > 0 && weight <= capacity && day >= lastCheck && day - lastCheck < interval;
}

void Lift::inspect(int day)
{
    require(day >= lastCheck);
    lastCheck = day;
}
} // namespace workshop
