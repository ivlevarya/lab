#pragma once

namespace workshop
{
struct Battery
{
    int charge{}, capacity{}, years{};
    bool weak() const;
    int recharge();
};
} // namespace workshop
