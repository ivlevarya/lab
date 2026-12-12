#pragma once
#include "Service.h"

namespace workshop
{
enum class PaymentMethod
{
    Cash,
    Card
};

struct Payment
{
    int order{}, amount{}, day{};
    PaymentMethod method = PaymentMethod::Cash;

    void validate(int orderId, int openedDay, int balance) const
    {
        if (order != orderId || amount <= 0 || day < openedDay || amount > balance)
            throw PaymentError();
    }
    bool onDay(int selectedDay, PaymentMethod selectedMethod) const
    {
        return day == selectedDay && method == selectedMethod;
    }
};

class Invoice
{
    int order{}, amount{}, openedDay{};
    std::vector<Payment> payments;

  public:
    Invoice(int order, int amount, int openedDay)
        : order(order), amount(amount), openedDay(openedDay)
    {
        require(order > 0 && amount > 0 && openedDay > 0);
    }
    void pay(const Payment &payment)
    {
        payment.validate(order, openedDay, balance());
        if (!payments.empty() && payment.day < payments.back().day)
            throw PaymentError();
        payments.push_back(payment);
    }
    int balance() const
    {
        int left = amount;
        for (const auto &payment : payments)
            left -= payment.amount;
        return left;
    }
    int received(int day, PaymentMethod method) const
    {
        int sum = 0;
        for (const auto &payment : payments)
            if (payment.onDay(day, method))
                sum += payment.amount;
        return sum;
    }
    int settlementDay() const
    {
        if (balance() != 0)
            throw PaymentError();
        return payments.back().day;
    }
};

struct Warranty
{
    Car car;
    int order{}, issued{}, days{}, distance{};

    bool covers(const Car &current, int day) const
    {
        return current.plate == car.plate && day >= issued && day - issued <= days &&
               current.km >= car.km && current.km - car.km <= distance;
    }
    int remaining(int day) const
    {
        require(day >= issued && days >= 0);
        return std::max(0, days - (day - issued));
    }
};

struct WarrantyClaim
{
    Warranty warranty;
    Car current;
    int day{};
    std::string complaint;

    void approve() const
    {
        if (complaint.empty() || !warranty.covers(current, day))
            throw WarrantyError();
    }
    int remaining() const
    {
        approve();
        return warranty.remaining(day);
    }
};

struct Expense
{
    int amount{}, day{};
    std::string reason;

    void validate() const
    {
        require(amount > 0 && day > 0 && !reason.empty());
    }
    bool onDay(int selectedDay) const
    {
        return day == selectedDay;
    }
};

struct CashBook
{
    std::vector<Invoice> invoices;
    std::vector<Expense> expenses;
    int openingCash{};

    void record(const Expense &expense)
    {
        expense.validate();
        expenses.push_back(expense);
    }
    long long income(int day, PaymentMethod method) const
    {
        long long total = 0;
        for (const auto &invoice : invoices)
            total += invoice.received(day, method);
        return total;
    }
    long long cashAtClose(int day) const
    {
        long long total = openingCash + income(day, PaymentMethod::Cash);
        for (const auto &expense : expenses)
            if (expense.onDay(day))
                total -= expense.amount;
        return total;
    }
};
} // namespace workshop
