#include "Billing.h"
#include "Console.h"
#include "Inventory.h"
#include "Schedule.h"
#include "Service.h"
#include "Vehicle.h"
#include "Workshop.h"
#include <iostream>
#include <sstream>
using namespace workshop;
#define CHECK(expr)                                                                                \
    do                                                                                             \
    {                                                                                              \
        if (!(expr))                                                                               \
            throw std::logic_error(#expr);                                                         \
    } while (false)
#define FAILS(type, expr)                                                                          \
    do                                                                                             \
    {                                                                                              \
        bool caught = false;                                                                       \
        try                                                                                        \
        {                                                                                          \
            expr;                                                                                  \
        }                                                                                          \
        catch (const type &)                                                                       \
        {                                                                                          \
            caught = true;                                                                         \
        }                                                                                          \
        CHECK(caught);                                                                             \
    } while (false)
int main()
{
#include "billing.inc"
#include "console.inc"
#include "inventory.inc"
#include "schedule.inc"
#include "service.inc"
#include "vehicle.inc"
#include "workshop.inc"
}
