#pragma once

#include "Discount.h"
#include "JobLine.h"
#include "schedule/Mechanic.h"
#include <vector>

namespace workshop
{
class Estimate
{
    std::vector<JobLine> jobs;
    int parts = 0;
    Discount discount{0, 0, 0};

  public:
    void add(const JobLine &job);
    void addParts(int value);
    void apply(const Discount &offer);
    int hours() const;
    int labor() const;
    int total() const;
    void assign(Mechanic &mechanic) const;
};
} // namespace workshop
