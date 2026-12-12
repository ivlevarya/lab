#include "WarrantyClaim.h"
#include "errors/WarrantyError.h"

namespace workshop
{
void WarrantyClaim::approve() const
{
    if (complaint.empty() || !warranty.covers(current, day))
        throw WarrantyError();
}

int WarrantyClaim::remaining() const
{
    approve();
    return warranty.remaining(day);
}
} // namespace workshop
