#pragma once
#include "Errors.h"
namespace workshop
{

struct Customer
{
    std::string name, phone;
    int limit{};
    bool consent = false;
    void validate() const
    {
        require(!name.empty() && phone.size() >= 7 &&
                phone.find_first_not_of("0123456789") == std::string::npos && limit >= 0);
    }
    void approve(int amount) const
    {
        validate();
        if (!consent)
            throw CustomerError();
        if (amount > limit)
            throw BudgetError();
    }
};
struct Car
{
    std::string plate, model;
    int year{}, km{};
    void driveTo(int reading)
    {
        if (reading < km)
            throw MileageError();
        km = reading;
    }
    int age(int now) const
    {
        require(year >= 1886 && now >= year);
        return now - year;
    }
};
struct Registration
{
    Customer owner;
    Car car;
    int expires{};
    bool valid(int day) const
    {
        return !car.plate.empty() && day <= expires;
    }
    void transfer(const Customer &buyer)
    {
        buyer.validate();
        owner = buyer;
    }
};
struct Oil
{
    int changed{}, interval{}, litres{};
    bool due(const Car &c) const
    {
        return c.km - changed >= interval;
    }
    void replace(const Car &c, int amount)
    {
        require(amount == litres && c.km >= changed);
        changed = c.km;
    }
};
struct Tire
{
    int pressure{}, target{}, tread{};
    bool safe() const
    {
        return tread >= 2 && pressure >= target - 10 && pressure <= target + 10;
    }
    int inflate()
    {
        require(pressure <= target);
        int added = target - pressure;
        pressure = target;
        return added;
    }
};
struct Battery
{
    int charge{}, capacity{}, years{};
    bool weak() const
    {
        return charge < 30 || years >= 5;
    }
    int recharge()
    {
        require(charge >= 0 && charge <= 100);
        int missing = capacity * (100 - charge) / 100;
        charge = 100;
        return missing;
    }
};
struct Brakes
{
    int front{}, rear{}, minimum{};
    bool worn() const
    {
        return std::min(front, rear) < minimum;
    }
    void replacePads(int thickness)
    {
        require(thickness >= minimum);
        front = rear = thickness;
    }
};
struct Inspection
{
    Tire tire;
    Battery battery;
    Brakes brakes;
    int faults() const
    {
        return !tire.safe() + battery.weak() + brakes.worn();
    }
    void allowTrip() const
    {
        if (faults())
            throw SafetyError();
    }
};
struct ServiceRecord
{
    Car car;
    int day{}, cost{};
    std::string operation;
    bool matches(const Car &other) const
    {
        return other.plate == car.plate;
    }
    int since(const Car &current) const
    {
        require(matches(current) && current.km >= car.km);
        return current.km - car.km;
    }
};
struct History
{
    Car car;
    std::vector<ServiceRecord> records;
    int interval{};
    void record(const ServiceRecord &entry)
    {
        require(entry.matches(car) && entry.cost >= 0);
        car.driveTo(entry.car.km);
        records.push_back(entry);
    }
    int spent() const
    {
        int sum = 0;
        for (const auto &r : records)
            sum += r.cost;
        return sum;
    }
    bool overdue(const Car &current) const
    {
        return !records.empty() && records.back().since(current) >= interval;
    }
};
} // namespace workshop
