#pragma once

#include "Mechanic.h"
#include <string>

namespace workshop
{
struct Training
{
    std::string topic;
    int level{}, fee{};
    bool eligible(const Mechanic &m) const;
    void certify(Mechanic &m, int budget) const;
};
} // namespace workshop
