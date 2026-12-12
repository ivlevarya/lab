#include "Appointment.h"
#include "errors/BookingError.h"

namespace workshop
{
bool Appointment::conflicts(const Appointment &other) const
{
    return !cancelled && !other.cancelled && (bay == other.bay || car.plate == other.car.plate) &&
           slot.overlaps(other.slot);
}

void Appointment::cancel(int today)
{
    if (today > slot.day || cancelled)
        throw BookingError();
    cancelled = true;
}
} // namespace workshop
