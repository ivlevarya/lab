#pragma once

namespace workshop
{
class Battery
{
  public:
    int charge{};//текущий заряд в процентах
    int capacity{};//полная ёмкость в ампер-часах (А·ч)
    int years{};//возраст аккумулятора в годах
    bool weak() const;//возвращает true, если заряд ниже 30% или аккумулятору 5 лет и больше
    int recharge();//устанавливает заряд на 100% и возвращает, сколько целых А·ч добавлено
};
} // namespace workshop
