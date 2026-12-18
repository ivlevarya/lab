#pragma once

namespace workshop
{
class Slot
{
  public:
    int day{}, start{}, end{};
    void validate() const;
    bool overlaps(const Slot &other) const;
};
} // namespace workshop
