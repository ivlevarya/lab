#pragma once

#include <string>

namespace workshop
{
class Tool//инструмент мастерской, например дрель
{
  public:
    std::string name;//название инструмента
    int uses{};//сколько раз инструмент использовали после последнего обслуживания
    int serviceAfter{};//после скольких использований инструмент нужно обслужить
    bool taken = false;//выдан ли инструмент
    void borrow();//выдаёт инструмент и ставит taken = true
    void giveBack();//отмечает возврат и увеличивает uses на единицу
    void maintain();//сбрасывает uses до нуля после обслуживания
};
} // namespace workshop
