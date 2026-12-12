#pragma once

#include "Slot.h"
#include "vehicle/Car.h"

namespace workshop
{
struct Appointment
{
    Car car;
    Slot slot;
    int bay{};
    bool cancelled = false;
    bool conflicts(const Appointment &other) const;
    void cancel(int today);
};
} // namespace workshop
