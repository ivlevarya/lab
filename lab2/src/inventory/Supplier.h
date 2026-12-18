#pragma once

#include <string>

namespace workshop
{
class Supplier//поставщик, у которого автомастерская закупает запчасти
{
  public:
    std::string name;
    std::string phone;
    int leadDays{};//сколько дней занимает доставка.
    int minimumOrder{};//минимальная сумма заказа в рублях

    int arrivalDay(int orderDay) const;//рассчитывает день доставки по формуле orderDay + leadDays
    void accept(int amount) const;//проверяет, что название и телефон заполнены, а сумма заказа amount не меньше установленного минимума
};
} // namespace workshop
