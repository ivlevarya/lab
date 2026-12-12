#pragma once

#include "Battery.h"
#include "Brakes.h"
#include "Tire.h"

namespace workshop
{
struct Inspection
{
    Tire tire;
    Battery battery;
    Brakes brakes;
    int faults() const;
    void allowTrip() const;
};
} // namespace workshop
