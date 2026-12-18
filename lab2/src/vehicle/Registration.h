#pragma once

#include "Car.h"
#include "Customer.h"

namespace workshop
{
class Registration
{
  public:
    Customer owner;
    Car car;
    int expires{};//хранит последний день действия регистрации
    bool valid(int day) const;//проверяет, что day <= expires и у машины указан госномер
    void transfer(const Customer &buyer);//меняет владельца автомобиля
};
} // namespace workshop
