#pragma once

#include <string>

namespace workshop
{
class Tool
{
  public:
    std::string name;
    int uses{}, serviceAfter{};
    bool taken = false;
    void borrow();
    void giveBack();
    void maintain();
};
} // namespace workshop
