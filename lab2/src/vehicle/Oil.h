#pragma once

#include "Car.h"

namespace workshop
{
class Oil
{
  public:
    int changed{}, interval{}, litres{};
    bool due(const Car &c) const;
    void replace(const Car &c, int amount);
};
} // namespace workshop
