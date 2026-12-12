#include "LaborRate.h"
#include "errors/Require.h"

namespace workshop
{
int LaborRate::charge(int hours, int grade) const
{
    require(hours > 0 && hours <= 8 && grade >= 1 && grade <= 3 && standard > 0 &&
            standard <= 10000 && advanced >= standard && advanced <= 10000);
    return hours * (grade == 1 ? standard : advanced);
}

int LaborRate::emergencyCharge(int hours, int grade) const
{
    require(emergencyPercent >= 0 && emergencyPercent <= 100);
    const int amount = charge(hours, grade);
    return amount + amount * emergencyPercent / 100;
}
} // namespace workshop
