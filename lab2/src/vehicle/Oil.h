#pragma once

#include "Car.h"

namespace workshop
{
class Oil
{
  public:
      int changed{};//пробег автомобиля при последней замене масла, в километрах 
      int interval{};//сколько километров можно проехать между заменами
      int litres{};//сколько литров масла нужно для замены
    bool due(const Car &c) const;//проверяет, пора ли менять масло
    void replace(const Car &c, int amount);//отмечает замену и записывает текущий пробег c.km в changed
};
} // namespace workshop
