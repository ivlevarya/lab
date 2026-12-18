#pragma once

#include <string>

namespace workshop
{
class Car
{
  public:
    std::string plate, model;
    int year{}, km{};
    void driveTo(int reading);//обновляет пробег машины
    int age(int now) const;//возвращает возраст машины в годах по формуле now - year
};
} // namespace workshop
