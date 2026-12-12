#pragma once
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>
namespace workshop
{
class InputError : public std::runtime_error
{
  public:
    InputError() : std::runtime_error("Некорректные данные")
    {
    }
};
class MileageError : public std::runtime_error
{
  public:
    MileageError() : std::runtime_error("Пробег уменьшился")
    {
    }
};
class BookingError : public std::runtime_error
{
  public:
    BookingError() : std::runtime_error("Время занято")
    {
    }
};
class SkillError : public std::runtime_error
{
  public:
    SkillError() : std::runtime_error("Недостаточная квалификация")
    {
    }
};
class EquipmentError : public std::runtime_error
{
  public:
    EquipmentError() : std::runtime_error("Оборудование недоступно")
    {
    }
};
class StockError : public std::runtime_error
{
  public:
    StockError() : std::runtime_error("Недостаточно деталей")
    {
    }
};
class CompatibilityError : public std::runtime_error
{
  public:
    CompatibilityError() : std::runtime_error("Деталь не подходит")
    {
    }
};
class OrderError : public std::runtime_error
{
  public:
    OrderError() : std::runtime_error("Недопустимый этап заказа")
    {
    }
};
class BudgetError : public std::runtime_error
{
  public:
    BudgetError() : std::runtime_error("Превышен бюджет")
    {
    }
};
class PaymentError : public std::runtime_error
{
  public:
    PaymentError() : std::runtime_error("Неверная сумма платежа")
    {
    }
};
class WarrantyError : public std::runtime_error
{
  public:
    WarrantyError() : std::runtime_error("Гарантия недействительна")
    {
    }
};
class SafetyError : public std::runtime_error
{
  public:
    SafetyError() : std::runtime_error("Небезопасное состояние автомобиля")
    {
    }
};
class CustomerError : public std::runtime_error
{
  public:
    CustomerError() : std::runtime_error("Клиент не дал согласие")
    {
    }
};
inline void require(bool condition)
{
    if (!condition)
        throw InputError();
}
} // namespace workshop
