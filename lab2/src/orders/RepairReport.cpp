#include "RepairReport.h"
#include "errors/MileageError.h"
#include "errors/Require.h"

namespace workshop
{
void RepairReport::validate(const Intake &intake, const Slot &slot) const
{
    require(day >= slot.day && !notes.empty() && mileage <= 10000000);
    if (mileage < intake.car.km)
        throw MileageError();
    inspection.allowTrip();
}

ServiceRecord RepairReport::record(Car car, int cost) const
{
    car.driveTo(mileage);
    return {car, day, cost, notes};
}
} // namespace workshop
