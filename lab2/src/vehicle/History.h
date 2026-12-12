#pragma once

#include "Car.h"
#include "ServiceRecord.h"
#include <vector>

namespace workshop
{
struct History
{
    Car car;
    std::vector<ServiceRecord> records;
    int interval{};
    void record(const ServiceRecord &entry);
    int spent() const;
    bool overdue(const Car &current) const;
};
} // namespace workshop
