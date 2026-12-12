#pragma once

#include "Warranty.h"
#include "vehicle/Car.h"
#include <string>

namespace workshop
{
struct WarrantyClaim
{
    Warranty warranty;
    Car current;
    int day{};
    std::string complaint;

    void approve() const;
    int remaining() const;
};
} // namespace workshop
