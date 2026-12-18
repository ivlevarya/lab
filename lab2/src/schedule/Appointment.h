#pragma once

#include "Slot.h"
#include "vehicle/Car.h"

namespace workshop
{
class Appointment
{
  public:
    Car car;//автомобиль, который записали
    Slot slot;//день и время записи
    int bay{};//номер ремонтного поста
    bool cancelled = false;//отменена ли запись
    bool conflicts(const Appointment &other) const;//проверяет, мешают ли две записи друг другу.Если обе действуют и их время пересекается, конфликт возникает при совпадении номера поста или госномера автомобиля.Например, две разные машины нельзя записать на один пост с 10:00 до 11 : 00.
    void cancel(int today);//Отменить запись можно до дня визита или в сам день визита.
};
} // namespace workshop
