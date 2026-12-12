#include "Training.h"
#include "errors/BudgetError.h"
#include "errors/SkillError.h"

namespace workshop
{
bool Training::eligible(const Mechanic &m) const
{
    return m.grade + 1 == level;
}

void Training::certify(Mechanic &m, int budget) const
{
    if (!eligible(m))
        throw SkillError();
    if (fee > budget)
        throw BudgetError();
    ++m.grade;
}
} // namespace workshop
