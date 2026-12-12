#pragma once

#include <stdexcept>

namespace workshop
{
class OrderError : public std::runtime_error
{
  public:
    OrderError();
};
} // namespace workshop
