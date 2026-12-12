#pragma once
#include "Schedule.h"
#include "Vehicle.h"

namespace workshop
{
struct LaborRate
{
    int standard{}, advanced{}, emergencyPercent{};

    int charge(int hours, int grade) const
    {
        require(hours > 0 && hours <= 8 && grade >= 1 && grade <= 3 && standard > 0 &&
                standard <= 10000 && advanced >= standard && advanced <= 10000);
        return hours * (grade == 1 ? standard : advanced);
    }
    int emergencyCharge(int hours, int grade) const
    {
        require(emergencyPercent >= 0 && emergencyPercent <= 100);
        const int amount = charge(hours, grade);
        return amount + amount * emergencyPercent / 100;
    }
};

struct JobLine
{
    std::string description;
    int labor{}, hours{}, grade{};

    void validate() const
    {
        require(!description.empty() && labor > 0 && labor <= 160000 && hours > 0 && hours <= 8 &&
                grade >= 1 && grade <= 3);
    }
    void assign(Mechanic &mechanic) const
    {
        validate();
        mechanic.assign(grade, hours);
    }
};

class Service
{
  public:
    virtual ~Service() = default;
    virtual JobLine quote(const LaborRate &rate, const Inspection &inspection) const = 0;
    virtual bool recommended(const Inspection &inspection, const Car &car) const = 0;
};

class OilChange : public Service
{
    Oil oil;
    int hours{};
    std::string oilType;

  public:
    OilChange(Oil oil, int hours, const std::string &oilType)
        : oil(oil), hours(hours), oilType(oilType)
    {
    }
    JobLine quote(const LaborRate &rate, const Inspection &) const override
    {
        return {"Замена масла (" + oilType + ")", rate.charge(hours, 1), hours, 1};
    }
    bool recommended(const Inspection &, const Car &car) const override
    {
        return oil.due(car);
    }
};

class BrakeRepair : public Service
{
    int baseHours{}, extraHours{};
    bool urgent{};

  public:
    BrakeRepair(int baseHours, int extraHours, bool urgent)
        : baseHours(baseHours), extraHours(extraHours), urgent(urgent)
    {
    }
    JobLine quote(const LaborRate &rate, const Inspection &inspection) const override
    {
        const int hours = baseHours + (inspection.brakes.worn() ? extraHours : 0);
        const int amount = urgent ? rate.emergencyCharge(hours, 3) : rate.charge(hours, 3);
        return {"Ремонт тормозов", amount, hours, 3};
    }
    bool recommended(const Inspection &inspection, const Car &) const override
    {
        return inspection.brakes.worn();
    }
};

class Diagnostics : public Service
{
    int baseHours{}, complexHours{}, threshold{};

  public:
    Diagnostics(int baseHours, int complexHours, int threshold)
        : baseHours(baseHours), complexHours(complexHours), threshold(threshold)
    {
    }
    JobLine quote(const LaborRate &rate, const Inspection &inspection) const override
    {
        const int hours = inspection.faults() >= threshold ? complexHours : baseHours;
        return {"Диагностика", rate.charge(hours, 2), hours, 2};
    }
    bool recommended(const Inspection &inspection, const Car &) const override
    {
        return inspection.faults() > 0;
    }
};

class TireService : public Service
{
    int wheels{}, hourlyWheels{};
    std::string season;

  public:
    TireService(int wheels, int hourlyWheels, const std::string &season)
        : wheels(wheels), hourlyWheels(hourlyWheels), season(season)
    {
    }
    JobLine quote(const LaborRate &rate, const Inspection &) const override
    {
        require(wheels > 0 && wheels <= 8 && hourlyWheels > 0 && hourlyWheels <= 8);
        const int hours = (wheels + hourlyWheels - 1) / hourlyWheels;
        return {"Шиномонтаж (" + season + ")", rate.charge(hours, 1), hours, 1};
    }
    bool recommended(const Inspection &inspection, const Car &) const override
    {
        return !inspection.tire.safe();
    }
};

struct Discount
{
    int percent{}, minimum{}, maximum{};

    bool applies(int amount) const
    {
        require(percent >= 0 && percent <= 100 && minimum >= 0 && maximum >= 0);
        return amount >= minimum;
    }
    int deduction(int amount) const
    {
        require(amount >= 0 && amount <= 100000000);
        if (!applies(amount))
            return 0;
        return static_cast<int>(std::min<long long>(maximum, 1LL * amount * percent / 100));
    }
};

class Estimate
{
    std::vector<JobLine> jobs;
    int parts = 0;
    Discount discount{0, 0, 0};

  public:
    void add(const JobLine &job)
    {
        job.validate();
        require(hours() + job.hours <= 8);
        jobs.push_back(job);
    }
    void addParts(int value)
    {
        require(value > 0 && value <= 10000000 - parts);
        parts += value;
    }
    void apply(const Discount &offer)
    {
        offer.deduction(labor());
        discount = offer;
    }
    int hours() const
    {
        int sum = 0;
        for (const auto &job : jobs)
            sum += job.hours;
        return sum;
    }
    int labor() const
    {
        int sum = 0;
        for (const auto &job : jobs)
            sum += job.labor;
        return sum;
    }
    int total() const
    {
        return labor() - discount.deduction(labor()) + parts;
    }
    void assign(Mechanic &mechanic) const
    {
        auto candidate = mechanic;
        for (const auto &job : jobs)
            job.assign(candidate);
        mechanic = candidate;
    }
};

struct DiagnosticReport
{
    Inspection inspection;
    Mechanic mechanic;
    int day{};

    bool requiresAttention() const
    {
        require(day > 0 && mechanic.grade >= 2);
        return inspection.faults() > 0;
    }
    void clearForDelivery() const
    {
        if (requiresAttention())
            throw SafetyError();
    }
};

struct RoadTest
{
    Car car;
    Inspection inspection;
    int distance{};

    void perform()
    {
        require(distance > 0 && distance <= 50 && car.km >= 0 && car.km <= 10000000);
        inspection.allowTrip();
        car.driveTo(car.km + distance);
    }
    void confirm(const Car &original) const
    {
        require(car.plate == original.plate && car.km >= original.km &&
                car.km - original.km == distance);
    }
};
} // namespace workshop
