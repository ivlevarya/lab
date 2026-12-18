#pragma once

namespace workshop
{
class Tire
{
  public:
    int pressure{}, target{}, tread{};
    bool safe() const;
    int inflate();
};
} // namespace workshop
