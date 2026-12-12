#pragma once

#include <stdexcept>

namespace workshop
{
class StockError : public std::runtime_error
{
  public:
    StockError();
};
} // namespace workshop
