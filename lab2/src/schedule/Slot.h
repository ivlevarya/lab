#pragma once

namespace workshop
{
class Slot//хранит интервал записи в автомастерскую
{
  public:
    int day{};//порядковый номер дня, начиная с 1
    int start{};//час начала записи, например 9 для 09:00
    int end{};//час окончания записи, например 11 для 11:00
    void validate() const;//проверяет, что номер дня положительный, а часы удовлетворяют условию 0 <= start && start < end && end <= 24
    bool overlaps(const Slot &other) const;//проверяет, пересекаются ли две записи в один и тот же день
};
} // namespace workshop
