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
    int baseHours{};//базовая длительность работы
    int extraHours{};//дополнительные часы, если колодки изношены
    bool urgent{};//нужно ли применить надбавку за срочность

  public:
    BrakeRepair(int baseHours, int extraHours, bool urgent);
    JobLine quote(const LaborRate &rate, const Inspection &inspection) const override;//проверяет inspection.brakes.worn(). При износе колодок к базовому времени добавляется extraHours
    bool recommended(const Inspection &inspection, const Car &) const override;//возвращает true, если колодки изношены
};
} // namespace workshop
