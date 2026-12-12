#include "Estimate.h"
#include "errors/Require.h"

namespace workshop
{
void Estimate::add(const JobLine &job)
{
    job.validate();
    require(hours() + job.hours <= 8);
    jobs.push_back(job);
}

void Estimate::addParts(int value)
{
    require(value > 0 && value <= 10000000 - parts);
    parts += value;
}

void Estimate::apply(const Discount &offer)
{
    offer.deduction(labor());
    discount = offer;
}

int Estimate::hours() const
{
    int sum = 0;
    for (const auto &job : jobs)
        sum += job.hours;
    return sum;
}

int Estimate::labor() const
{
    int sum = 0;
    for (const auto &job : jobs)
        sum += job.labor;
    return sum;
}

int Estimate::total() const
{
    return labor() - discount.deduction(labor()) + parts;
}

void Estimate::assign(Mechanic &mechanic) const
{
    auto candidate = mechanic;
    for (const auto &job : jobs)
        job.assign(candidate);
    mechanic = candidate;
}
} // namespace workshop
