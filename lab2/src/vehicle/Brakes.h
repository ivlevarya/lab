#pragma once

namespace workshop
{
class Brakes
{
  public:
    int front{}, rear{}, minimum{};
    bool worn() const;
    void replacePads(int thickness);
};
} // namespace workshop
