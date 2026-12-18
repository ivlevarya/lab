#pragma once

#include <string>

namespace workshop
{
class Customer
{
  public:
    std::string name, phone;
    int limit{};
    bool consent = false;
    void validate() const;
    void approve(int amount) const;
};
} // namespace workshop
