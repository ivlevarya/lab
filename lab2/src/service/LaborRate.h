#pragma once

namespace workshop
{
class LaborRate//хранит тарифы, по которым мастерская рассчитывает стоимость работ для клиента
{
  public:
    int standard{};//обычная ставка в рублях за час
    int advanced{};//повышенная ставка в рублях за час
    int emergencyPercent{};//процент надбавки за срочный ремонт
    int charge(int hours, int grade) const;//умножает число часов на ставку
    int emergencyCharge(int hours, int grade) const;//сначала вызывает charge(), затем прибавляет надбавку
};
} // namespace workshop
