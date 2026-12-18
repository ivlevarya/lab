#pragma once

#include "Mechanic.h"
#include <string>

namespace workshop
{
class Training//курс повышения квалификации механика
{
  public:
    std::string topic;//тема курса
    int level{};//разряд, который механик получит после курса
    int fee{};//стоимость обучения в рублях
    bool eligible(const Mechanic &m) const;//проверяет, может ли механик пройти курс. Целевой разряд должен быть ровно на один выше текущего: m.grade + 1 == level
    void certify(Mechanic &m, int budget) const;//проверяет разряд и бюджет, затем повышает разряд механика на один
};
} // namespace workshop
