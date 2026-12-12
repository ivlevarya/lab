#pragma once

#include <stdexcept>

namespace workshop
{
class CustomerError : public std::runtime_error
{
  public:
    CustomerError();
};
} // namespace workshop
