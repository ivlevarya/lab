#include "DiagnosticReport.h"
#include "errors/Require.h"
#include "errors/SafetyError.h"

namespace workshop
{
bool DiagnosticReport::requiresAttention() const
{
    require(day > 0 && mechanic.grade >= 2);
    return inspection.faults() > 0;
}

void DiagnosticReport::clearForDelivery() const
{
    if (requiresAttention())
        throw SafetyError();
}
} // namespace workshop
