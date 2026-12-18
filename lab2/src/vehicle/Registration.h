#pragma once

#include "Car.h"
#include "Customer.h"

namespace workshop
{
class Registration
{
  public:
    Customer owner;
    Car car;
    int expires{};
    bool valid(int day) const;
    void transfer(const Customer &buyer);
};
} // namespace workshop
