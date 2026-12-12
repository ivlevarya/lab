#include "Tire.h"
#include "errors/Require.h"

namespace workshop
{
bool Tire::safe() const
{
    return tread >= 2 && pressure >= target - 10 && pressure <= target + 10;
}

int Tire::inflate()
{
    require(pressure <= target);
    int added = target - pressure;
    pressure = target;
    return added;
}
} // namespace workshop
