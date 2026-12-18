#pragma once

namespace workshop
{
class Battery
{
  public:
    int charge{}, capacity{}, years{};
    bool weak() const;
    int recharge();
};
} // namespace workshop
