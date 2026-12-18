#pragma once

namespace workshop
{
class Discount//описывает скидку на стоимость работ в смете
{
  public:
    int percent{};//процент скидки, от 0 до 100
    int minimum{};//минимальная сумма работ, с которой действует скидка
    int maximum{};//максимальная сумма самой скидки в рублях

    bool applies(int amount) const;//проверяет настройки скидки и возвращает true, если amount >= minimum
    int deduction(int amount) const;//возвращает, сколько рублей нужно вычесть. Если сумма ниже порога, результат 0
};
} // namespace workshop
