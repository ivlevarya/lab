#pragma once

namespace workshop
{
struct Tire
{
    int pressure{}, target{}, tread{};
    bool safe() const;
    int inflate();
};
} // namespace workshop
