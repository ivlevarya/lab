#pragma once

#include "Mechanic.h"

namespace workshop
{
class Team
{
  public:
    Mechanic lead, helper;
    int bonus{};
    int payroll() const;
    void distribute(int level, int hours);
};
} // namespace workshop
