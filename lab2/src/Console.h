#pragma once

#include "orders/WorkOrder.h"
#include "orders/Workshop.h"
#include "vehicle/Inspection.h"
#include <iosfwd>
#include <string>

namespace workshop
{
class Console
{
    std::istream &input;//поток ввода
    std::ostream &output;//поток вывода
    Workshop shop;//объект мастерской, который хранит заказы, расписание и склад.

    std::string line(const char *prompt);//Показывает подсказку и читает строку.

    int number(const char *prompt);//Читает целое число. При неверном вводе выбрасывает InputError.

    Inspection inspect();//Читает показания шин, аккумулятора и тормозов и собирает Inspection.
    //Обрабатывают запись машины, добавление услуги в смету и резервирование детали.
    void book();

    void quote(WorkOrder &order);

    void reserve(WorkOrder &order);
    //Обрабатывают завершение ремонта, оплату и вывод отчёта.

    void finish(int id);

    void pay(WorkOrder &order);

    void report();

    void execute(int choice);//	Выбирает действие по номеру пункта меню

  public:
    Console(std::istream &input, std::ostream &output);

    void run();//	Показывает меню в цикле, обрабатывает ошибки и завершает работу при выборе 0 или конце ввода.
};

void runMenu(std::istream &input, std::ostream &output);
} // namespace workshop
