#include "OilChange.h"

namespace workshop
{
OilChange::OilChange(Oil oil, int hours, const std::string &oilType)
    : oil(oil), hours(hours), oilType(oilType)
{
}

JobLine OilChange::quote(const LaborRate &rate, const Inspection &) const
{
    return {"Замена масла (" + oilType + ")", rate.charge(hours, 1), hours, 1};
}

bool OilChange::recommended(const Inspection &, const Car &car) const
{
    return oil.due(car);
}
} // namespace workshop
