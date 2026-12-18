#pragma once

#include "schedule/Mechanic.h"
#include "vehicle/Inspection.h"

namespace workshop
{
class DiagnosticReport
{
  public:
    Inspection inspection;
    Mechanic mechanic;
    int day{};

    bool requiresAttention() const;
    void clearForDelivery() const;
};
} // namespace workshop
