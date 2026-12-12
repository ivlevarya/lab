#pragma once

#include <stdexcept>

namespace workshop
{
class MileageError : public std::runtime_error
{
  public:
    MileageError();
};
} // namespace workshop
