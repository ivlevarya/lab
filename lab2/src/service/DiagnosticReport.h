#pragma once

#include "schedule/Mechanic.h"
#include "vehicle/Inspection.h"

namespace workshop
{
class DiagnosticReport//отчёт механика о диагностике автомобиля
{
  public:
    Inspection inspection;//результаты осмотра шин, аккумулятора и тормозов
    Mechanic mechanic;//механик, который провёл диагностику
    int day{};//порядковый номер дня диагностики

    bool requiresAttention() const;//проверяет, что day > 0, а разряд механика не ниже второго
    void clearForDelivery() const;//проверяет, можно ли выдать машину клиенту
};
} // namespace workshop
