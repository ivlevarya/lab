#pragma once

#include "PaymentMethod.h"

namespace workshop
{
class Payment
{
  public:
    int order{}, amount{}, day{};
    PaymentMethod method = PaymentMethod::Cash;

    void validate(int orderId, int openedDay, int balance) const;
    bool onDay(int selectedDay, PaymentMethod selectedMethod) const;
};
} // namespace workshop
