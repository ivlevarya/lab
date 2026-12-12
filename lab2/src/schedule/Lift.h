#pragma once

namespace workshop
{
struct Lift
{
    int capacity{}, lastCheck{}, interval{};
    bool ready(int weight, int day) const;
    void inspect(int day);
};
} // namespace workshop
