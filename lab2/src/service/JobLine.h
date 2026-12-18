#pragma once

#include "schedule/Mechanic.h"
#include <string>

namespace workshop
{
class JobLine
{
  public:
    std::string description;
    int labor{}, hours{}, grade{};

    void validate() const;
    void assign(Mechanic &mechanic) const;
};
} // namespace workshop
