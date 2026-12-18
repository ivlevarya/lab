#pragma once

namespace workshop
{
class Discount
{
  public:
    int percent{}, minimum{}, maximum{};

    bool applies(int amount) const;
    int deduction(int amount) const;
};
} // namespace workshop
