#pragma once

#include "Payment.h"
#include "PaymentMethod.h"
#include <vector>

namespace workshop
{
class Invoice
{
    int order{}, amount{}, openedDay{};
    std::vector<Payment> payments;

  public:
    Invoice(int order, int amount, int openedDay);
    void pay(const Payment &payment);
    int balance() const;
    int received(int day, PaymentMethod method) const;
    int settlementDay() const;
};
} // namespace workshop
