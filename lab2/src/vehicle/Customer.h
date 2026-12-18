#pragma once

#include <string>

namespace workshop
{
class Customer
{
  public:
    std::string name, phone;
    int limit{}; //максимальная сумма, которую клиент согласен потратить на ремонт, в рублях. {} задаёт начальное значение 0
    bool consent = false;
    void validate() const;//проверяет, что имя заполнено, телефон содержит минимум семь цифр, а бюджет неотрицательный.
    void approve(int amount) const;//проверяет, можно ли согласовать ремонт на сумму amount рублей
};
} // namespace workshop
