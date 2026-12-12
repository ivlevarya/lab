#include "Calendar.h"
#include "errors/BookingError.h"
#include "errors/Require.h"

namespace workshop
{
void Calendar::book(const Appointment &visit)
{
    visit.slot.validate();
    require(visit.slot.start >= opens && visit.slot.end <= closes && !visit.cancelled);
    for (const auto &a : visits)
        if (a.conflicts(visit))
            throw BookingError();
    visits.push_back(visit);
}

int Calendar::load(int day) const
{
    int hours = 0;
    for (const auto &a : visits)
        if (!a.cancelled && a.slot.day == day)
            hours += a.slot.end - a.slot.start;
    return hours;
}
} // namespace workshop
