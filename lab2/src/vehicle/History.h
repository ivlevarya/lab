#pragma once

#include "Car.h"
#include "ServiceRecord.h"
#include <vector>

namespace workshop
{
class History
{
  public:
    Car car;
    std::vector<ServiceRecord> records;
    int interval{};
    void record(const ServiceRecord &entry);
    int spent() const;
    bool overdue(const Car &current) const;
};
} // namespace workshop
