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
    int wheels{};//количество колёс
    int hourlyWheels{};//сколько колёс можно обслужить за час
    std::string season;//название сезона

  public:
    TireService(int wheels, int hourlyWheels, const std::string &season);
    JobLine quote(const LaborRate &rate, const Inspection &) const override;//рассчитывает длительность с округлением вверх по формуле (wheels + hourlyWheels - 1) / hourlyWheels
    bool recommended(const Inspection &inspection, const Car &) const override;//возвращает !inspection.tire.safe(). В этой модели шиномонтаж рекомендуется, если осмотр показал проблему с давлением или глубиной протектора.
};
} // namespace workshop
