#include "Discount.h"
#include "errors/Require.h"
#include <algorithm>

namespace workshop
{
bool Discount::applies(int amount) const
{
    require(percent >= 0 && percent <= 100 && minimum >= 0 && maximum >= 0);
    return amount >= minimum;
}

int Discount::deduction(int amount) const
{
    require(amount >= 0 && amount <= 100000000);
    if (!applies(amount))
        return 0;
    return static_cast<int>(std::min<long long>(maximum, 1LL * amount * percent / 100));
}
} // namespace workshop
