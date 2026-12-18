#pragma once

#include "vehicle/Car.h"
#include <string>

namespace workshop
{
class Part//описывает запчасть на складе автомастерской
{
  public:
    std::string sku;//артикул, по которому склад находит запчасть, например "FILTER"
    std::string name;//название детали, например "Масляный фильтр"
    std::string model;//модель автомобиля, для которой подходит деталь. Значение "*" означает, что деталь подходит для любой модели
    int price{};

    void validate() const;//проверяет, что артикул, название и модель заполнены, а цена лежит в диапазоне от 1 до 1 000 000 рублей
    void checkFit(const Car &car) const;//проверяет совместимость с конкретной машиной
};
} // namespace workshop
