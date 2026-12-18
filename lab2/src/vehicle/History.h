#pragma once

#include "Car.h"
#include "ServiceRecord.h"
#include <vector>

namespace workshop
{
class History
{
  public:
    Car car;
    std::vector<ServiceRecord> records;
    int interval{};//интервал между обслуживаниями в километрах
    void record(const ServiceRecord &entry);//добавляет запись в историю. Сначала проверяет госномер и стоимость, затем обновляет сохранённый пробег
    int spent() const;//возвращает сумму всех расходов на обслуживание в рублях
    bool overdue(const Car &current) const;//проверяет, пора ли снова на обслуживание. Берёт последнюю запись и сравнивает пробег после неё с interval
};
} // namespace workshop
