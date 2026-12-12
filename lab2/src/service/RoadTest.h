#pragma once

#include "vehicle/Car.h"
#include "vehicle/Inspection.h"

namespace workshop
{
struct RoadTest
{
    Car car;
    Inspection inspection;
    int distance{};

    void perform();
    void confirm(const Car &original) const;
};
} // namespace workshop
