#include "Intake.h"
#include "errors/Require.h"

namespace workshop
{
void Intake::validate() const
{
    customer.validate();
    require(!car.plate.empty() && !car.model.empty() && car.km >= 0 && car.km <= 10000000 &&
            car.year >= 1886 && car.year <= 2100 && weight > 0 && !complaint.empty());
}

Appointment Intake::visit(const Slot &slot, const Bay &bay) const
{
    validate();
    return {car, slot, bay.number};
}
} // namespace workshop
