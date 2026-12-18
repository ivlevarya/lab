#pragma once

#include "schedule/Appointment.h"
#include "schedule/Bay.h"
#include "schedule/Slot.h"
#include "vehicle/Car.h"
#include "vehicle/Customer.h"
#include "vehicle/Inspection.h"
#include <string>

namespace workshop
{
class Intake//хранит данные приёмки автомобиля
{
  public:
    Customer customer;
    Car car;
    Inspection inspection;
    int weight{};
    std::string complaint;//с чем обратился клиент, например «Слышен скрип при торможении».

    void validate() const;//проверяет данные клиента, госномер, модель, год выпуска, пробег, положительную массу и заполненную жалобу
    Appointment visit(const Slot &slot, const Bay &bay) const;//ызывает validate() и формирует Appointment из автомобиля, времени slot и номера поста bay.number
};
} // namespace workshop
