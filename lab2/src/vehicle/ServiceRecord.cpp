#include "ServiceRecord.h"
#include "errors/Require.h"

namespace workshop
{
bool ServiceRecord::matches(const Car &other) const
{
    return other.plate == car.plate;
}

int ServiceRecord::since(const Car &current) const
{
    require(matches(current) && current.km >= car.km);
    return current.km - car.km;
}
} // namespace workshop
