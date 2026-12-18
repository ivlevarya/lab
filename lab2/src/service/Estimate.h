#pragma once

#include "Discount.h"
#include "JobLine.h"
#include "schedule/Mechanic.h"
#include <vector>

namespace workshop
{
class Estimate//смета ремонта. 
{
    std::vector<JobLine> jobs;//список работ
    int parts = 0;//общая стоимость деталей
    Discount discount{0, 0, 0};//скидка

  public:
    void add(const JobLine &job);//Проверяет и добавляет работу. Общая длительность сметы не должна превышать 8 часов.
    void addParts(int value);//Прибавляет стоимость деталей к parts
    void apply(const Discount &offer);//Проверяет и сохраняет условия скидки.
    int hours() const;//Складывает часы всех работ.
    int labor() const;//Складывает стоимость всех работ.
    int total() const;//	Возвращает стоимость работ со скидкой плюс стоимость деталей.
    void assign(Mechanic &mechanic) const;//Назначает механику работы из сметы с учётом разряда и свободных часов.
};
} // namespace workshop
