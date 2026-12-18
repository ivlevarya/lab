#pragma once

#include "Lift.h"

namespace workshop
{
class Bay//ремонтный пост, место в мастерской, где обслуживают автомобиль
{
  public:
    int number{};//ID
    Lift lift;//подъёмник
    bool busy = false;//признак занятости
    void occupy(int weight, int day);//занимает пост
    void freeBay();//освобождает пост после ремонта
};
} // namespace workshop
