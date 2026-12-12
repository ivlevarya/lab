#include "Mechanic.h"
#include "errors/Require.h"
#include "errors/SkillError.h"

namespace workshop
{
void Mechanic::assign(int level, int duration)
{
    if (grade < level)
        throw SkillError();
    require(duration > 0 && hours + duration <= 8);
    hours += duration;
}

int Mechanic::pay() const
{
    return hours * rate;
}
} // namespace workshop
