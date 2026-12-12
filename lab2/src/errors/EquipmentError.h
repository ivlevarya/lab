#pragma once

#include <stdexcept>

namespace workshop
{
class EquipmentError : public std::runtime_error
{
  public:
    EquipmentError();
};
} // namespace workshop
