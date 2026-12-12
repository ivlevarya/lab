#pragma once

#include <string>

namespace workshop
{
struct Car
{
    std::string plate, model;
    int year{}, km{};
    void driveTo(int reading);
    int age(int now) const;
};
} // namespace workshop
