#pragma once

#include "Intake.h"
#include "schedule/Slot.h"
#include "vehicle/Car.h"
#include "vehicle/Inspection.h"
#include "vehicle/ServiceRecord.h"
#include <string>

namespace workshop
{
class RepairReport//отчёт о выполненном ремонте
{
  public:
    Inspection inspection;//итоговый осмотр
    int mileage{};//пробег после ремонта 
    int day{};//день завершения
    std::string notes;//описание работ

    void validate(const Intake &intake, const Slot &slot) const;//проверяет отчёт перед завершением ремонта
    ServiceRecord record(Car car, int cost) const;//создаёт запись для истории обслуживания
};
} // namespace workshop
