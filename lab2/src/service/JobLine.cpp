#include "JobLine.h"
#include "errors/Require.h"

namespace workshop
{
void JobLine::validate() const
{
    require(!description.empty() && labor > 0 && labor <= 160000 && hours > 0 && hours <= 8 &&
            grade >= 1 && grade <= 3);
}

void JobLine::assign(Mechanic &mechanic) const
{
    validate();
    mechanic.assign(grade, hours);
}
} // namespace workshop
