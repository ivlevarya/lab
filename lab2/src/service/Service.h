#pragma once

#include "JobLine.h"
#include "LaborRate.h"
#include "vehicle/Car.h"
#include "vehicle/Inspection.h"

namespace workshop
{
class Service
{
  public:
    virtual ~Service();
    virtual JobLine quote(const LaborRate &rate, const Inspection &inspection) const = 0;
    virtual bool recommended(const Inspection &inspection, const Car &car) const = 0;
};
} // namespace workshop
