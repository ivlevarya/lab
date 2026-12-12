#include "Car.h"
#include "errors/MileageError.h"
#include "errors/Require.h"

namespace workshop
{
void Car::driveTo(int reading)
{
    if (reading < km)
        throw MileageError();
    km = reading;
}

int Car::age(int now) const
{
    require(year >= 1886 && now >= year);
    return now - year;
}
} // namespace workshop
