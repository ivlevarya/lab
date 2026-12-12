#pragma once

#include <string>

namespace workshop
{
struct Expense
{
    int amount{}, day{};
    std::string reason;

    void validate() const;
    bool onDay(int selectedDay) const;
};
} // namespace workshop
