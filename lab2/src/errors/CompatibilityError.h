#pragma once

#include <stdexcept>

namespace workshop
{
class CompatibilityError : public std::runtime_error
{
  public:
    CompatibilityError();
};
} // namespace workshop
