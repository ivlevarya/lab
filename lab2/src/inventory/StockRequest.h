#pragma once

#include "Part.h"
#include "vehicle/Car.h"
#include <string>

namespace workshop
{
class StockRequest
{
  public:
    Car car;
    std::string sku;
    int order{}, quantity{};

    int estimate(const Part &part) const;
    bool sameItem(const StockRequest &other) const;
};
} // namespace workshop
