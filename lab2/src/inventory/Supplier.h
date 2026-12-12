#pragma once

#include <string>

namespace workshop
{
struct Supplier
{
    std::string name, phone;
    int leadDays{}, minimumOrder{};

    int arrivalDay(int orderDay) const;
    void accept(int amount) const;
};
} // namespace workshop
