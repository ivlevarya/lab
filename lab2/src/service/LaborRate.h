#pragma once

namespace workshop
{
struct LaborRate
{
    int standard{}, advanced{}, emergencyPercent{};

    int charge(int hours, int grade) const;
    int emergencyCharge(int hours, int grade) const;
};
} // namespace workshop
