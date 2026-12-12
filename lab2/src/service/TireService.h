#pragma once

#include "JobLine.h"
#include "LaborRate.h"
#include "Service.h"
#include "vehicle/Car.h"
#include "vehicle/Inspection.h"
#include <string>

namespace workshop
{
class TireService : public Service
{
    int wheels{}, hourlyWheels{};
    std::string season;

  public:
    TireService(int wheels, int hourlyWheels, const std::string &season);
    JobLine quote(const LaborRate &rate, const Inspection &) const override;
    bool recommended(const Inspection &inspection, const Car &) const override;
};
} // namespace workshop
