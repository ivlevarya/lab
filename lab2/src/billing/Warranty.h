#pragma once

#include "vehicle/Car.h"

namespace workshop
{
class Warranty
{
  public:
    Car car;
    int order{}, issued{}, days{}, distance{};

    bool covers(const Car &current, int day) const;
    int remaining(int day) const;
};
} // namespace workshop
