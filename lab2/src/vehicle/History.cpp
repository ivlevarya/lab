#include "History.h"
#include "errors/Require.h"

namespace workshop
{
void History::record(const ServiceRecord &entry)
{
    require(entry.matches(car) && entry.cost >= 0);
    car.driveTo(entry.car.km);
    records.push_back(entry);
}

int History::spent() const
{
    int sum = 0;
    for (const auto &r : records)
        sum += r.cost;
    return sum;
}

bool History::overdue(const Car &current) const
{
    return !records.empty() && records.back().since(current) >= interval;
}
} // namespace workshop
