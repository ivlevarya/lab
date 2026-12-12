#include "Bay.h"
#include "errors/EquipmentError.h"
#include "errors/Require.h"

namespace workshop
{
void Bay::occupy(int weight, int day)
{
    if (busy || !lift.ready(weight, day))
        throw EquipmentError();
    busy = true;
}

void Bay::freeBay()
{
    require(busy);
    busy = false;
}
} // namespace workshop
