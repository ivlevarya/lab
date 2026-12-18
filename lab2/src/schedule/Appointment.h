#pragma once

#include "Slot.h"
#include "vehicle/Car.h"

namespace workshop
{
class Appointment
{
  public:
    Car car;
    Slot slot;
    int bay{};
    bool cancelled = false;
    bool conflicts(const Appointment &other) const;
    void cancel(int today);
};
} // namespace workshop
