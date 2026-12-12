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
    std::istream &input;
    std::ostream &output;
    Workshop shop;

    std::string line(const char *prompt);

    int number(const char *prompt);

    Inspection inspect();

    void book();

    void quote(WorkOrder &order);

    void reserve(WorkOrder &order);

    void finish(int id);

    void pay(WorkOrder &order);

    void report();

    void execute(int choice);

  public:
    Console(std::istream &input, std::ostream &output);

    void run();
};

void runMenu(std::istream &input, std::ostream &output);
} // namespace workshop
