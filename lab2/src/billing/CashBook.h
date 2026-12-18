#pragma once

#include "Expense.h"
#include "Invoice.h"
#include "PaymentMethod.h"
#include <vector>

namespace workshop
{
class CashBook
{
  public:
    std::vector<Invoice> invoices;
    std::vector<Expense> expenses;
    int openingCash{};

    void record(const Expense &expense);
    long long income(int day, PaymentMethod method) const;
    long long cashAtClose(int day) const;
};
} // namespace workshop
