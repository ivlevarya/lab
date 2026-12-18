#pragma once

#include "JobLine.h"
#include "LaborRate.h"
#include "Service.h"
#include "vehicle/Car.h"
#include "vehicle/Inspection.h"

namespace workshop
{
class Diagnostics : public Service//услуга диагностики автомобиля
{
    int baseHours{};//длительность обычной диагностики
    int complexHours{};//полная длительность расширенной диагностики.
    int threshold{};//число неисправностей, начиная с которого нужна расширенная диагностика

  public:
    Diagnostics(int baseHours, int complexHours, int threshold);
    JobLine quote(const LaborRate &rate, const Inspection &inspection) const override;//вызывает inspection.faults(). Если число неисправностей достигло порога, метод выбирает complexHours, иначе — baseHours
    bool recommended(const Inspection &inspection, const Car &) const override;//возвращает true при наличии хотя бы одной неисправности
};
} // namespace workshop
