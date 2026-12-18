#pragma once

#include "schedule/Mechanic.h"
#include <string>

namespace workshop
{
class JobLine//одна работа в смете ремонта
{
  public:
    std::string description;//название или описание работы
    int labor{};//стоимость самой работы в рублях
    int hours{}; //длительность работы в часах.
    int grade{};//необходимый разряд механика

    void validate() const;//проверяет, что описание заполнено, стоимость от 1 до 160 000 рублей, длительность от 1 до 8 часов, а разряд от 1 до 3
    void assign(Mechanic &mechanic) const;//сначала проверяет строку сметы, затем вызывает mechanic.assign(grade, hours)
};
} // namespace workshop
