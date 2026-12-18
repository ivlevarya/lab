#pragma once

#include "Warranty.h"
#include "vehicle/Car.h"
#include <string>

namespace workshop
{
class WarrantyClaim//обращение клиента по гарантии. Например, после ремонта клиент сообщил, что снова появился стук.
{
  public:
    Warranty warranty;//гарантия, по которой обращается клиент
    Car current;//текущие данные машины, включая госномер и пробег
    int day{};//день обращения
    std::string complaint;//описание проблемы

    void approve() const;//проверяет, что жалоба заполнена и гарантия покрывает обращение. Для этого он вызывает warranty.covers(current, day)
    int remaining() const;//сначала вызывает approve(), а затем возвращает, сколько дней гарантии оставалось на день обращения.
};
} // namespace workshop
