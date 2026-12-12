#pragma once
#include <stdexcept>
#include <string>
#define CHECK(expr)                                                                                \
    do                                                                                             \
    {                                                                                              \
        if (!(expr))                                                                               \
            throw std::logic_error(__FILE__ ":" + std::to_string(__LINE__) + ": " #expr);          \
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
