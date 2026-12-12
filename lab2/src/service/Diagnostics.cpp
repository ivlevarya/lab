#include "Diagnostics.h"

namespace workshop
{
Diagnostics::Diagnostics(int baseHours, int complexHours, int threshold)
    : baseHours(baseHours), complexHours(complexHours), threshold(threshold)
{
}

JobLine Diagnostics::quote(const LaborRate &rate, const Inspection &inspection) const
{
    const int hours = inspection.faults() >= threshold ? complexHours : baseHours;
    return {"Диагностика", rate.charge(hours, 2), hours, 2};
}

bool Diagnostics::recommended(const Inspection &inspection, const Car &) const
{
    return inspection.faults() > 0;
}
} // namespace workshop
