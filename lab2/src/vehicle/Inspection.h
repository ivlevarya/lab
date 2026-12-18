#pragma once

#include "Battery.h"
#include "Brakes.h"
#include "Tire.h"

namespace workshop
{
class Inspection//описывает осмотр автомобиля
{
  public:
    Tire tire;
    Battery battery;
    Brakes brakes;
    int faults() const;
    void allowTrip() const;
};
} // namespace workshop
