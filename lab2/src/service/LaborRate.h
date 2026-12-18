#pragma once

namespace workshop
{
class LaborRate
{
  public:
    int standard{}, advanced{}, emergencyPercent{};

    int charge(int hours, int grade) const;
    int emergencyCharge(int hours, int grade) const;
};
} // namespace workshop
