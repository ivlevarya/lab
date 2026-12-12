#include "Invoice.h"
#include "errors/PaymentError.h"
#include "errors/Require.h"

namespace workshop
{
Invoice::Invoice(int order, int amount, int openedDay)
    : order(order), amount(amount), openedDay(openedDay)
{
    require(order > 0 && amount > 0 && openedDay > 0);
}

void Invoice::pay(const Payment &payment)
{
    payment.validate(order, openedDay, balance());
    if (!payments.empty() && payment.day < payments.back().day)
        throw PaymentError();
    payments.push_back(payment);
}

int Invoice::balance() const
{
    int left = amount;
    for (const auto &payment : payments)
        left -= payment.amount;
    return left;
}

int Invoice::received(int day, PaymentMethod method) const
{
    int sum = 0;
    for (const auto &payment : payments)
        if (payment.onDay(day, method))
            sum += payment.amount;
    return sum;
}

int Invoice::settlementDay() const
{
    if (balance() != 0)
        throw PaymentError();
    return payments.back().day;
}
} // namespace workshop
