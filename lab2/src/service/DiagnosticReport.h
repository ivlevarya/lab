#pragma once

#include "schedule/Mechanic.h"
#include "vehicle/Inspection.h"

namespace workshop
{
struct DiagnosticReport
{
    Inspection inspection;
    Mechanic mechanic;
    int day{};

    bool requiresAttention() const;
    void clearForDelivery() const;
};
} // namespace workshop
