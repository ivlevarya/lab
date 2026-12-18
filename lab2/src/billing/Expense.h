#pragma once

#include <string>

namespace workshop
{
class Expense
{
  public:
    int amount{}, day{};
    std::string reason;

    void validate() const;
    bool onDay(int selectedDay) const;
};
} // namespace workshop
