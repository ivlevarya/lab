#pragma once

#include "vehicle/Car.h"
#include <string>

namespace workshop
{
struct Part
{
    std::string sku, name, model;
    int price{};

    void validate() const;
    void checkFit(const Car &car) const;
};
} // namespace workshop
