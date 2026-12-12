#include "Oil.h"
#include "errors/Require.h"

namespace workshop
{
bool Oil::due(const Car &c) const
{
    return c.km - changed >= interval;
}

void Oil::replace(const Car &c, int amount)
{
    require(amount == litres && c.km >= changed);
    changed = c.km;
}
} // namespace workshop
