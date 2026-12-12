#include "Expense.h"
#include "errors/Require.h"

namespace workshop
{
void Expense::validate() const
{
    require(amount > 0 && day > 0 && !reason.empty());
}

bool Expense::onDay(int selectedDay) const
{
    return day == selectedDay;
}
} // namespace workshop
