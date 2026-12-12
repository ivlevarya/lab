#include "Shift.h"

namespace workshop
{
bool Shift::covers(const Slot &job) const
{
    return slot.day == job.day && slot.start <= job.start && job.end <= slot.end &&
           !(job.start <= breakHour && breakHour < job.end);
}

int Shift::remaining() const
{
    return slot.end - slot.start - 1 - worker.hours;
}
} // namespace workshop
