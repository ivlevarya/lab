#pragma once

#include "Mechanic.h"
#include "Slot.h"

namespace workshop
{
class Shift//смена механика
{
  public:
    Mechanic worker;
    Slot slot;//День, час начала и час окончания всей смены.
    int breakHour{};//Час начала обеда
    bool covers(const Slot &job) const;//проверяет интервал конкретной работы
    int remaining() const;//считает свободные часы по формуле slot.end - slot.start - 1 - worker.hours. Единица в формуле — час обеда.
};
} // namespace workshop
