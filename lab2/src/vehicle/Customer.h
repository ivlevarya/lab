#pragma once

#include <string>

namespace workshop
{
struct Customer
{
    std::string name, phone;
    int limit{};
    bool consent = false;
    void validate() const;
    void approve(int amount) const;
};
} // namespace workshop
