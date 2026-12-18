#pragma once

#include "Appointment.h"
#include <vector>

namespace workshop
{
class Calendar//расписание автомастерской
{
  public:
    int opens{};//часы открытия
    int closes{};//и закрытия
    std::vector<Appointment> visits;//список записей
    void book(const Appointment &visit);//добавляет запись, если она действующая, её время корректно и укладывается в часы работы
    int load(int day) const;//складывает длительность всех действующих записей за выбранный день
};
} // namespace workshop
