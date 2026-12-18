#pragma once

#include "schedule/Appointment.h"
#include "schedule/Bay.h"
#include "schedule/Slot.h"
#include "vehicle/Car.h"
#include "vehicle/Customer.h"
#include "vehicle/Inspection.h"
#include <string>

namespace workshop
{
class Intake
{
  public:
    Customer customer;
    Car car;
    Inspection inspection;
    int weight{};
    std::string complaint;

    void validate() const;
    Appointment visit(const Slot &slot, const Bay &bay) const;
};
} // namespace workshop
