#pragma once

namespace workshop
{
struct Brakes
{
    int front{}, rear{}, minimum{};
    bool worn() const;
    void replacePads(int thickness);
};
} // namespace workshop
