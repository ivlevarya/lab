#pragma once

#include <string>

namespace workshop
{
class Supplier
{
  public:
    std::string name, phone;
    int leadDays{}, minimumOrder{};

    int arrivalDay(int orderDay) const;
    void accept(int amount) const;
};
} // namespace workshop
