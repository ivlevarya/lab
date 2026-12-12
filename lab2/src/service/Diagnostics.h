#pragma once

#include "JobLine.h"
#include "LaborRate.h"
#include "Service.h"
#include "vehicle/Car.h"
#include "vehicle/Inspection.h"

namespace workshop
{
class Diagnostics : public Service
{
    int baseHours{}, complexHours{}, threshold{};

  public:
    Diagnostics(int baseHours, int complexHours, int threshold);
    JobLine quote(const LaborRate &rate, const Inspection &inspection) const override;
    bool recommended(const Inspection &inspection, const Car &) const override;
};
} // namespace workshop
