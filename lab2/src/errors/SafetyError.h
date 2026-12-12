#pragma once

#include <stdexcept>

namespace workshop
{
class SafetyError : public std::runtime_error
{
  public:
    SafetyError();
};
} // namespace workshop
