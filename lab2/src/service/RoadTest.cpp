#include "RoadTest.h"
#include "errors/Require.h"

namespace workshop
{
void RoadTest::perform()
{
    require(distance > 0 && distance <= 50 && car.km >= 0 && car.km <= 10000000);
    inspection.allowTrip();
    car.driveTo(car.km + distance);
}

void RoadTest::confirm(const Car &original) const
{
    require(car.plate == original.plate && car.km >= original.km &&
            car.km - original.km == distance);
}
} // namespace workshop
