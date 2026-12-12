#include "Payment.h"
#include "errors/PaymentError.h"

namespace workshop
{
void Payment::validate(int orderId, int openedDay, int balance) const
{
    if (order != orderId || amount <= 0 || day < openedDay || amount > balance)
        throw PaymentError();
}

bool Payment::onDay(int selectedDay, PaymentMethod selectedMethod) const
{
    return day == selectedDay && method == selectedMethod;
}
} // namespace workshop
