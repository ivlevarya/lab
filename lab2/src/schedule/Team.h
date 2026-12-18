#pragma once

#include "Mechanic.h"

namespace workshop
{
class Team//бригада из двух механиков
{
  public:
    Mechanic lead;//хранит ведущего механика
    Mechanic helper;//помощник
    int bonus{};//хранит общую премию в рублях
    int payroll() const;//рассчитывает общую оплату бригады по формуле lead.pay() + helper.pay() + bonus
    void distribute(int level, int hours);//делит часы работы между механиками. Помощник получает hours / 2 с округлением вниз, а ведущий — оставшиеся часы
};
} // namespace workshop
