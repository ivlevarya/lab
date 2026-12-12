#pragma once

#include <string>

namespace workshop
{
struct Tool
{
    std::string name;
    int uses{}, serviceAfter{};
    bool taken = false;
    void borrow();
    void giveBack();
    void maintain();
};
} // namespace workshop
