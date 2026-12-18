#pragma once

#include "Supplier.h"
#include "SupplyLine.h"

namespace workshop
{
class Delivery
{
  public:
    Supplier supplier;
    SupplyLine line;
    int orderedDay{};
    int arrivedDay{};

    bool late() const;//сравнивает фактический день доставки с ожидаемым, который рассчитывает supplier.arrivalDay(orderedDay)
    void validate() const;//проверяет, что поставка не могла прийти раньше дня заказа
};
} // namespace workshop
