#pragma once

#include "Intake.h"
#include "schedule/Slot.h"
#include "vehicle/Car.h"
#include "vehicle/Inspection.h"
#include "vehicle/ServiceRecord.h"
#include <string>

namespace workshop
{
class RepairReport
{
  public:
    Inspection inspection;
    int mileage{}, day{};
    std::string notes;

    void validate(const Intake &intake, const Slot &slot) const;
    ServiceRecord record(Car car, int cost) const;
};
} // namespace workshop
