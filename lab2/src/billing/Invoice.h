#pragma once

#include "Payment.h"
#include "PaymentMethod.h"
#include <vector>

namespace workshop
{
class Invoice//счёт за ремонт. Он хранит итоговую сумму и все платежи по ней, поэтому клиент может платить частями.
{
    int order{};//номер заказа
    int amount{}; //полная сумма счёта в рублях
    int openedDay{};//день выставления счёта.
    std::vector<Payment> payments;//список принятых платежей

  public:
    Invoice(int order, int amount, int openedDay);//Создаёт счёт и проверяет, что номер заказа, сумма и номер дня положительные.
    void pay(const Payment &payment);//	Проверяет платёж и добавляет его в список. Сумма должна укладываться в остаток, а дата — быть не раньше предыдущего платежа.
    int balance() const;//Возвращает остаток к оплате: сумму счёта за вычетом всех платежей.
    int received(int day, PaymentMethod method) const;//Складывает платежи за указанный день, внесённые указанным способом — наличными или картой.
    int settlementDay() const;//	Возвращает день полной оплаты. Если остаток ещё есть, выбрасывает PaymentError
};
} // namespace workshop
