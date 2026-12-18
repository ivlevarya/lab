#pragma once

#include <string>

namespace workshop
{
class Mechanic
{
  public:
    std::string name;
    int grade{}, rate{}, hours = 0;
    void assign(int level, int duration);
    int pay() const;
};
} // namespace workshop
