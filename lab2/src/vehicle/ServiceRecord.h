#pragma once

#include "Car.h"
#include <string>

namespace workshop
{
class ServiceRecord
{
  public:
    Car car;
    int day{}, cost{};
    std::string operation;
    bool matches(const Car &other) const;
    int since(const Car &current) const;
};
} // namespace workshop
