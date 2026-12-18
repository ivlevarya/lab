#pragma once

#include <string>

namespace workshop
{
class Expense//запись о расходе автомастерской, например об оплате уборки.
{
  public:
    int amount{}, day{};
    std::string reason;

    void validate() const;//проверяет, что сумма и номер дня положительные, а причина заполнена.
    bool onDay(int selectedDay) const;//сравнивает day с выбранным днём
};
} // namespace workshop
