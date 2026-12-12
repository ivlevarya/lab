#pragma once

#include "JobLine.h"
#include "LaborRate.h"
#include "Service.h"
#include "vehicle/Car.h"
#include "vehicle/Inspection.h"
#include "vehicle/Oil.h"
#include <string>

namespace workshop
{
class OilChange : public Service
{
    Oil oil;
    int hours{};
    std::string oilType;

  public:
    OilChange(Oil oil, int hours, const std::string &oilType);
    JobLine quote(const LaborRate &rate, const Inspection &) const override;
    bool recommended(const Inspection &, const Car &car) const override;
};
} // namespace workshop
