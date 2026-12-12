#pragma once

#include "Mechanic.h"
#include "Slot.h"

namespace workshop
{
struct Shift
{
    Mechanic worker;
    Slot slot;
    int breakHour{};
    bool covers(const Slot &job) const;
    int remaining() const;
};
} // namespace workshop
