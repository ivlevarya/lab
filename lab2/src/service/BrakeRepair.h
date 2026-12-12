#pragma once

#include "JobLine.h"
#include "LaborRate.h"
#include "Service.h"
#include "vehicle/Car.h"
#include "vehicle/Inspection.h"

namespace workshop
{
class BrakeRepair : public Service
{
    int baseHours{}, extraHours{};
    bool urgent{};

  public:
    BrakeRepair(int baseHours, int extraHours, bool urgent);
    JobLine quote(const LaborRate &rate, const Inspection &inspection) const override;
    bool recommended(const Inspection &inspection, const Car &) const override;
};
} // namespace workshop
