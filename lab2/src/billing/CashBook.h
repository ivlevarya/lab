#pragma once

#include "Expense.h"
#include "Invoice.h"
#include "PaymentMethod.h"
#include <vector>

namespace workshop
{
class CashBook//кассовая книга мастерской
{
  public:
    std::vector<Invoice> invoices;//список счетов. Каждый счёт хранит принятые по нему платежи
    std::vector<Expense> expenses;//список расходов
    int openingCash{};//сколько наличных было в кассе в начале дня

    void record(const Expense &expense);//проверяет расход через expense.validate() и добавляет его в список
    long long income(int day, PaymentMethod method) const;//складывает платежи по всем счетам за выбранный день и по заданному способу оплаты
    long long cashAtClose(int day) const;//прибавляет к openingCash наличные поступления и вычитает расходы за этот день
};
} // namespace workshop
