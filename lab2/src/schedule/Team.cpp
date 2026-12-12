#include "Team.h"
#include "errors/Require.h"

namespace workshop
{
int Team::payroll() const
{
    return lead.pay() + helper.pay() + bonus;
}

void Team::distribute(int level, int hours)
{
    require(hours >= 2 && helper.hours + hours / 2 <= 8);
    lead.assign(level, hours - hours / 2);
    helper.assign(0, hours / 2);
}
} // namespace workshop
