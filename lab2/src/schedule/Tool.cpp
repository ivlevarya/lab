#include "Tool.h"
#include "errors/EquipmentError.h"
#include "errors/Require.h"

namespace workshop
{
void Tool::borrow()
{
    if (taken || uses >= serviceAfter)
        throw EquipmentError();
    taken = true;
}

void Tool::giveBack()
{
    require(taken);
    taken = false;
    ++uses;
}

void Tool::maintain()
{
    require(!taken);
    uses = 0;
}
} // namespace workshop
