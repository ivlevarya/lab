#pragma once

#include "JobLine.h"
#include "LaborRate.h"
#include "vehicle/Car.h"
#include "vehicle/Inspection.h"

namespace workshop
{
class Service//общий интерфейс услуг автомастерской. От него наследуются OilChange, BrakeRepair, Diagnostics и TireService.
{
  public:
    virtual ~Service();
    virtual JobLine quote(const LaborRate &rate, const Inspection &inspection) const = 0;//рассчитывает работу для сметы и возвращает JobLine с описанием, ценой, длительностью и требуемым разрядом.
    virtual bool recommended(const Inspection &inspection, const Car &car) const = 0;//возвращает true, если услугу стоит рекомендовать для этой машины. Например, ремонт тормозов рекомендуется при изношенных колодках.
};
} // namespace workshop
