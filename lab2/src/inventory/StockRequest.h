#pragma once

#include "Part.h"
#include "vehicle/Car.h"
#include <string>

namespace workshop
{
class StockRequest//заявка на запчасти для конкретного ремонта
{
  public:
    Car car;//машина, для которой нужны запчасти
    std::string sku;//артикул детали
    int order{};//номер заказа на ремонт
    int quantity{};//сколько деталей нужно

    int estimate(const Part &part) const;//проверяет артикул, количество и совместимость детали с машиной. Затем возвращает стоимость
    bool sameItem(const StockRequest &other) const;//проверяет, совпадают ли номер заказа, артикул и госномер машины
};
} // namespace workshop
