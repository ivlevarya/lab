#include "CashBook.h"

namespace workshop
{
void CashBook::record(const Expense &expense)
{
    expense.validate();
    expenses.push_back(expense);
}

long long CashBook::income(int day, PaymentMethod method) const
{
    long long total = 0;
    for (const auto &invoice : invoices)
        total += invoice.received(day, method);
    return total;
}

long long CashBook::cashAtClose(int day) const
{
    long long total = openingCash + income(day, PaymentMethod::Cash);
    for (const auto &expense : expenses)
        if (expense.onDay(day))
            total -= expense.amount;
    return total;
}
} // namespace workshop
