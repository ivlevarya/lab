#pragma once

#include <stdexcept>

namespace workshop
{
class WarrantyError : public std::runtime_error
{
  public:
    WarrantyError();
};
} // namespace workshop
