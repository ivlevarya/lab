#pragma once

#include <stdexcept>

namespace workshop
{
class InputError : public std::runtime_error
{
  public:
    InputError();
};
} // namespace workshop
