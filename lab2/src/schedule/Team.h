#pragma once

#include "Mechanic.h"

namespace workshop
{
struct Team
{
    Mechanic lead, helper;
    int bonus{};
    int payroll() const;
    void distribute(int level, int hours);
};
} // namespace workshop
