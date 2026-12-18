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
    int hours{};//длительность работы
    std::string oilType;//тип масла

  public:
    OilChange(Oil oil, int hours, const std::string &oilType);//сохраняет данные для услуги. oil хранит пробег последней замены, интервал и объём масла.
    JobLine quote(const LaborRate &rate, const Inspection &) const override;//формирует строку сметы
    bool recommended(const Inspection &, const Car &car) const override;//вызывает oil.due(car) и проверяет по пробегу, пора ли менять масло
};
} // namespace workshop
