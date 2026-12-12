#include "Schedule.h"
#include "Vehicle.h"
#include <iostream>
using namespace workshop;
#define CHECK(expr)                                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        if (!(expr))                                                                                                   \
            throw std::logic_error(#expr);                                                                             \
    } while (false)
#define FAILS(type, expr)                                                                                              \
    do                                                                                                                 \
    {                                                                                                                  \
        bool caught = false;                                                                                           \
        try                                                                                                            \
        {                                                                                                              \
            expr;                                                                                                      \
        }                                                                                                              \
        catch (const type &)                                                                                           \
        {                                                                                                              \
            caught = true;                                                                                             \
        }                                                                                                              \
        CHECK(caught);                                                                                                 \
    } while (false)
int main()
{
#include "schedule.inc"
#include "vehicle.inc"
}
