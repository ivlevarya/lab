#pragma once

#include <stdexcept>

namespace workshop
{
class BookingError : public std::runtime_error
{
  public:
    BookingError();
};
} // namespace workshop
