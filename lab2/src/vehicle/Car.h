#pragma once

#include <string>

namespace workshop
{
class Car
{
  public:
    std::string plate, model;
    int year{}, km{};
    void driveTo(int reading);
    int age(int now) const;
};
} // namespace workshop
