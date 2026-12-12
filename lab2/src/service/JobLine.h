#pragma once

#include "schedule/Mechanic.h"
#include <string>

namespace workshop
{
struct JobLine
{
    std::string description;
    int labor{}, hours{}, grade{};

    void validate() const;
    void assign(Mechanic &mechanic) const;
};
} // namespace workshop
