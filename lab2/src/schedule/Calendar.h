#pragma once

#include "Appointment.h"
#include <vector>

namespace workshop
{
struct Calendar
{
    int opens{}, closes{};
    std::vector<Appointment> visits;
    void book(const Appointment &visit);
    int load(int day) const;
};
} // namespace workshop
