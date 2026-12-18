#pragma once

#include "vehicle/Car.h"
#include "vehicle/Inspection.h"

namespace workshop
{
class RoadTest//пробная поездка после ремонта
{
  public:
    Car car;//хранит копию автомобиля для проверки
    Inspection inspection;//результаты осмотра
    int distance{};//запланированное расстояние в километрах

    void perform();//проверяет, что расстояние от 1 до 50 км и осмотр допускает поездку. Затем прибавляет distance к пробегу в car.
    void confirm(const Car &original) const;//сравнивает результат с данными машины до поездки. Госномер должен совпадать, а пробег должен увеличиться ровно на distance
};
} // namespace workshop
