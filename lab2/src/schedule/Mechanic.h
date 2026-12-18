#pragma once

#include <string>

namespace workshop
{
class Mechanic
{
  public:
    std::string name;
    int grade{};//квалификационный разряд
    int rate{}; //ставка в рублях за час
    int hours = 0;//сколько часов работы уже назначено
    void assign(int level, int duration);//назначает работу. Метод добавляет duration к hours, если разряда хватает, длительность положительная и общая нагрузка не превышает 8 часов.
    int pay() const;//рассчитывает оплату по формуле hours * rate
};
} // namespace workshop
