#pragma once

namespace workshop
{
struct Slot
{
    int day{}, start{}, end{};
    void validate() const;
    bool overlaps(const Slot &other) const;
};
} // namespace workshop
