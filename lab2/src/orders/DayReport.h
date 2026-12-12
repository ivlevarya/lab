#pragma once

#include "WorkOrder.h"

namespace workshop
{
struct DayReport
{
    int day{}, bookedHours{}, completed{};
    long long cash{}, card{};

    void summarize(const WorkOrder &order);
    long long income() const;
};
} // namespace workshop
