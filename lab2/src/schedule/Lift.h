#pragma once

namespace workshop
{
class Lift
{
  public:
    int capacity{}, lastCheck{}, interval{};
    bool ready(int weight, int day) const;
    void inspect(int day);
};
} // namespace workshop
