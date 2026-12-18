#pragma once

#include "WorkOrder.h"

namespace workshop
{
class DayReport//отчёт мастерской за один день
{
  public:
    int day{}, bookedHours{}, completed{};
    long long cash{}, card{};

    void summarize(const WorkOrder &order);
    long long income() const;
};
} // namespace workshop
