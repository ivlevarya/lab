#include "TireService.h"
#include "errors/Require.h"

namespace workshop
{
TireService::TireService(int wheels, int hourlyWheels, const std::string &season)
    : wheels(wheels), hourlyWheels(hourlyWheels), season(season)
{
}

JobLine TireService::quote(const LaborRate &rate, const Inspection &) const
{
    require(wheels > 0 && wheels <= 8 && hourlyWheels > 0 && hourlyWheels <= 8);
    const int hours = (wheels + hourlyWheels - 1) / hourlyWheels;
    return {"Шиномонтаж (" + season + ")", rate.charge(hours, 1), hours, 1};
}

bool TireService::recommended(const Inspection &inspection, const Car &) const
{
    return !inspection.tire.safe();
}
} // namespace workshop
