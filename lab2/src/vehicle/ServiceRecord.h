#pragma once

#include "Car.h"
#include <string>

namespace workshop
{
class ServiceRecord//запись об обслуживании автомобиля
{
  public:
    Car car;
    int day{};//порядковый номер дня, когда выполнили работу
    int cost{};//стоимость работы в рублях
    std::string operation;//описание работы, например "Замена масла"
    bool matches(const Car &other) const;//проверяет, совпадает ли госномер other с госномером автомобиля в записи
    int since(const Car &current) const;//возвращает, сколько километров машина проехала после обслуживания
};
} // namespace workshop
