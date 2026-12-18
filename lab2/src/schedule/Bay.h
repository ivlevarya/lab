#pragma once

#include "Lift.h"

namespace workshop
{
class Bay
{
  public:
    int number{};
    Lift lift;
    bool busy = false;
    void occupy(int weight, int day);
    void freeBay();
};
} // namespace workshop
