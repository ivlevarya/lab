#include "InventoryAudit.h"
#include "errors/Require.h"

namespace workshop
{
int InventoryAudit::discrepancy(const Bin &bin) const
{
    require(sku == bin.part.sku && day > 0 && counted >= bin.reserved && counted <= 10000);
    return counted - bin.onHand;
}

void InventoryAudit::reconcile(Bin &bin) const
{
    bin.onHand += discrepancy(bin);
}
} // namespace workshop
