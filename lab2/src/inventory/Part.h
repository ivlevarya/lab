#pragma once

#include "vehicle/Car.h"
#include <string>

namespace workshop
{
class Part
{
  public:
    std::string sku, name, model;
    int price{};

    void validate() const;
    void checkFit(const Car &car) const;
};
} // namespace workshop
