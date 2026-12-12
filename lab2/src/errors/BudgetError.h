#pragma once

#include <stdexcept>

namespace workshop
{
class BudgetError : public std::runtime_error
{
  public:
    BudgetError();
};
} // namespace workshop
