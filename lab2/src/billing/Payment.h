#pragma once

#include "PaymentMethod.h"

namespace workshop
{
class Payment//один платёж по заказу на ремонт
{
  public:
    int order{};//номер заказа, за который внесли оплату
    int amount{};//сумма платежа в рублях
    int day{};//порядковый номер дня оплаты
    PaymentMethod method = PaymentMethod::Cash;//способ оплаты. По умолчанию PaymentMethod::Cash

    void validate(int orderId, int openedDay, int balance) const;//проверяет, что платёж относится к нужному заказу, внесён в день открытия счёта или позже, а сумма положительная и не превышает остаток к оплате.
    bool onDay(int selectedDay, PaymentMethod selectedMethod) const;//возвращает true, только если совпадают и день, и способ оплаты. Метод используется при подсчёте выручки за день отдельно по наличным и карте.
};
} // namespace workshop
