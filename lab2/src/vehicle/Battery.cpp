#include "Battery.h"
#include "errors/Require.h"

namespace workshop
{
bool Battery::weak() const
{
    return charge < 30 || years >= 5;
}

int Battery::recharge()
{
    require(charge >= 0 && charge <= 100);
    int missing = capacity * (100 - charge) / 100;
    charge = 100;
    return missing;
}
} // namespace workshop
