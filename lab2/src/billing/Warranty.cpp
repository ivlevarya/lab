#include "Warranty.h"
#include "errors/Require.h"
#include <algorithm>

namespace workshop
{
bool Warranty::covers(const Car &current, int day) const
{
    return current.plate == car.plate && day >= issued && day - issued <= days &&
           current.km >= car.km && current.km - car.km <= distance;
}

int Warranty::remaining(int day) const
{
    require(day >= issued && days >= 0);
    return std::max(0, days - (day - issued));
}
} // namespace workshop
