#include "Console.h"
#include "Workshop.h"
#include <iostream>
#include <sstream>

namespace workshop
{
namespace
{
class Console
{
    std::istream &input;
    std::ostream &output;
    Workshop shop;

    std::string line(const char *prompt)
    {
        output << prompt << '\n';
        std::string answer;
        if (!std::getline(input, answer))
            throw InputError();
        return answer;
    }

    int number(const char *prompt)
    {
        std::istringstream stream(line(prompt));
        int value;
        char extra;
        if (!(stream >> value) || stream >> extra)
            throw InputError();
        return value;
    }

    Inspection inspect()
    {
        std::istringstream data(line("Введите 6 чисел: давление (кПа), протектор (мм), заряд (%), "
                                     "возраст АКБ (лет), передние и задние колодки (мм)"));
        int pressure, tread, charge, years, front, rear;
        char extra;
        if (!(data >> pressure >> tread >> charge >> years >> front >> rear) || data >> extra)
            throw InputError();
        require(pressure >= 0 && pressure <= 400 && tread >= 0 && tread <= 30 && charge >= 0 &&
                charge <= 100 && years >= 0 && years <= 30 && front >= 0 && front <= 40 &&
                rear >= 0 && rear <= 40);
        return {{pressure, 220, tread}, {charge, 60, years}, {front, rear, 3}};
    }

    void book()
    {
        Customer customer;
        customer.name = line("Имя клиента");
        customer.phone = line("Телефон (только цифры)");
        customer.limit = number("Согласованный бюджет (руб.)");
        const int consent = number("Клиент согласен на ремонт в пределах бюджета? 1 — да, 0 — нет");
        require(consent == 0 || consent == 1);
        customer.consent = consent == 1;

        Car car;
        car.plate = line("Госномер");
        car.model = line("Модель автомобиля");
        car.year = number("Год выпуска");
        car.km = number("Пробег (км)");
        const int weight = number("Масса автомобиля (кг)");
        const auto complaint = line("Жалоба клиента");
        const auto inspection = inspect();
        Slot slot;
        slot.day = number("День работы (порядковый номер от 1)");
        slot.start = number("Час начала");
        slot.end = number("Час окончания");
        const int id = shop.book({customer, car, inspection, weight, complaint}, slot);
        output << "Создан заказ №" << id << '\n';
    }

    void quote(WorkOrder &order)
    {
        const OilChange oil{{0, 10000, 4}, 1, "5W-30"};
        const BrakeRepair brakes{1, 1, false};
        const Diagnostics diagnostics{1, 2, 2};
        const TireService tires{4, 2, "сезонный"};
        const Service *catalog[] = {&oil, &brakes, &diagnostics, &tires};
        const int choice = number("1 — масло, 2 — тормоза, 3 — диагностика, 4 — шиномонтаж");
        require(choice >= 1 && choice <= 4);
        order.quote(*catalog[choice - 1], shop.rate);
        output << "Смета " << order.total() << " руб.\n";
    }

    void reserve(WorkOrder &order)
    {
        const auto sku = line("Код детали (FILTER или PADS)");
        const int quantity = number("Количество");
        const int amount = order.requestPart(shop.stock, sku, quantity);
        output << "Детали зарезервированы на " << amount << " руб.\n";
    }

    void finish(int id)
    {
        const int day = number("День завершения");
        const int mileage = number("Пробег после ремонта (км)");
        const auto notes = line("Выполненные работы");
        const auto inspection = inspect();
        shop.finish(id, {inspection, mileage, day, notes});
        output << "Ремонт завершён. К оплате " << shop.find(id).balance() << " руб.\n";
    }

    void pay(WorkOrder &order)
    {
        const int day = number("День оплаты");
        const int amount = number("Сумма (руб.)");
        const int method = number("1 — наличные, 2 — карта");
        require(method == 1 || method == 2);
        order.pay(amount, day, method == 1 ? PaymentMethod::Cash : PaymentMethod::Card);
        output << "Остаток " << order.balance() << " руб.\n";
    }

    void report()
    {
        const auto day = shop.report(number("День отчёта"));
        output << "Заказов завершено " << day.completed << ", часов в расписании "
               << day.bookedHours << ", оплачено " << day.income() << " руб.\n";
        for (const auto &sku : shop.stock.reorderList())
            output << "Пополнить запас " << sku << '\n';
    }

    void execute(int choice)
    {
        if (choice == 1)
        {
            book();
            return;
        }
        if (choice == 10)
        {
            report();
            return;
        }
        if (choice == 11)
        {
            const auto ids = shop.ordersFor(line("Госномер"));
            output << "Заказы автомобиля";
            for (const int id : ids)
                output << ' ' << id;
            output << '\n';
            return;
        }
        if (choice == 12)
        {
            shop.maintainLift(number("День осмотра подъёмника"));
            output << "Подъёмник проверен\n";
            return;
        }

        require(choice >= 2 && choice <= 9);
        const int id = number("Номер заказа");
        auto &order = shop.find(id);
        switch (choice)
        {
        case 2:
            quote(order);
            break;
        case 3:
            reserve(order);
            break;
        case 4:
            order.approve();
            output << "Смета согласована\n";
            break;
        case 5:
            shop.start(id, number("День начала"));
            output << "Ремонт начат\n";
            break;
        case 6:
            finish(id);
            break;
        case 7:
            pay(order);
            break;
        case 8: {
            const auto warranty = order.release();
            output << "Автомобиль выдан. Гарантия " << warranty.days << " дней или "
                   << warranty.distance << " км.\n";
            break;
        }
        case 9:
            shop.cancel(id, number("День отмены"));
            output << "Заказ отменён\n";
            break;
        }
    }

  public:
    Console(std::istream &input, std::ostream &output) : input(input), output(output)
    {
        shop.stock.add({{"FILTER", "Масляный фильтр", "*", 500}, 10, 0, 3});
        shop.stock.add({{"PADS", "Тормозные колодки", "*", 2500}, 4, 0, 2});
    }

    void run()
    {
        output << "Автомастерская\n";
        while (input)
        {
            try
            {
                const int choice = number(
                    "\n1. Записать автомобиль   2. Добавить услугу    3. Зарезервировать деталь\n"
                    "4. Согласовать смету    5. Начать ремонт      6. Завершить ремонт\n"
                    "7. Принять оплату       8. Выдать автомобиль  9. Отменить заказ\n"
                    "10. Отчёт за день      11. Найти заказы      12. Осмотреть подъёмник\n"
                    "0. Выход");
                if (choice == 0)
                    break;
                execute(choice);
            }
            catch (const std::runtime_error &error)
            {
                if (input)
                    output << "Ошибка. " << error.what() << '\n';
            }
        }
    }
};
} // namespace

void runMenu(std::istream &input, std::ostream &output)
{
    Console console(input, output);
    console.run();
}
} // namespace workshop
