#pragma once

namespace workshop
{
struct Discount
{
    int percent{}, minimum{}, maximum{};

    bool applies(int amount) const;
    int deduction(int amount) const;
};
} // namespace workshop
