#include "Inspection.h"
#include "errors/SafetyError.h"

namespace workshop
{
int Inspection::faults() const
{
    return !tire.safe() + battery.weak() + brakes.worn();
}

void Inspection::allowTrip() const
{
    if (faults())
        throw SafetyError();
}
} // namespace workshop
