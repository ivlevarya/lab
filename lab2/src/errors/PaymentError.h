#pragma once

#include <stdexcept>

namespace workshop
{
class PaymentError : public std::runtime_error
{
  public:
    PaymentError();
};
} // namespace workshop
