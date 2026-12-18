#pragma once

#include "Part.h"

namespace workshop
{
class SupplyLine//одна позиция в заказе поставщику
{
  public:
    Part part;//какую запчасть закупаем
    int quantity{};//сколько штук заказываем
    int unitCost{};//закупочная цена одной штуки

    int total() const;//проверяет данные детали, количество и закупочную цену, затем возвращает quantity * unitCost
    void setQuantity(int newQuantity);//меняет quantity, если новое количество от 1 до 1000 включительно
};
} // namespace workshop
