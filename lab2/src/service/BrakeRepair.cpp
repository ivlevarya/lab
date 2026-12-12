#include "BrakeRepair.h"

namespace workshop
{
BrakeRepair::BrakeRepair(int baseHours, int extraHours, bool urgent)
    : baseHours(baseHours), extraHours(extraHours), urgent(urgent)
{
}

JobLine BrakeRepair::quote(const LaborRate &rate, const Inspection &inspection) const
{
    const int hours = baseHours + (inspection.brakes.worn() ? extraHours : 0);
    const int amount = urgent ? rate.emergencyCharge(hours, 3) : rate.charge(hours, 3);
    return {"Ремонт тормозов", amount, hours, 3};
}

bool BrakeRepair::recommended(const Inspection &inspection, const Car &) const
{
    return inspection.brakes.worn();
}
} // namespace workshop
