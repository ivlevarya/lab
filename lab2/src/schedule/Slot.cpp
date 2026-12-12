#include "Slot.h"
#include "errors/Require.h"

namespace workshop
{
void Slot::validate() const
{
    require(day > 0 && start >= 0 && start < end && end <= 24);
}

bool Slot::overlaps(const Slot &other) const
{
    return day == other.day && start < other.end && other.start < end;
}
} // namespace workshop
