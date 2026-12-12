#pragma once
#include "Vehicle.h"
namespace workshop
{

struct Slot
{
    int day{}, start{}, end{};
    void validate() const
    {
        require(day > 0 && start >= 0 && start < end && end <= 24);
    }
    bool overlaps(const Slot &other) const
    {
        return day == other.day && start < other.end && other.start < end;
    }
};
struct Mechanic
{
    std::string name;
    int grade{}, rate{}, hours = 0;
    void assign(int level, int duration)
    {
        if (grade < level)
            throw SkillError();
        require(duration > 0 && hours + duration <= 8);
        hours += duration;
    }
    int pay() const
    {
        return hours * rate;
    }
};
struct Shift
{
    Mechanic worker;
    Slot slot;
    int breakHour{};
    bool covers(const Slot &job) const
    {
        return slot.day == job.day && slot.start <= job.start && job.end <= slot.end &&
               !(job.start <= breakHour && breakHour < job.end);
    }
    int remaining() const
    {
        return slot.end - slot.start - 1 - worker.hours;
    }
};
struct Lift
{
    int capacity{}, lastCheck{}, interval{};
    bool ready(int weight, int day) const
    {
        return weight > 0 && weight <= capacity && day >= lastCheck && day - lastCheck < interval;
    }
    void inspect(int day)
    {
        require(day >= lastCheck);
        lastCheck = day;
    }
};
struct Bay
{
    int number{};
    Lift lift;
    bool busy = false;
    void occupy(int weight, int day)
    {
        if (busy || !lift.ready(weight, day))
            throw EquipmentError();
        busy = true;
    }
    void freeBay()
    {
        require(busy);
        busy = false;
    }
};
struct Tool
{
    std::string name;
    int uses{}, serviceAfter{};
    bool taken = false;
    void borrow()
    {
        if (taken || uses >= serviceAfter)
            throw EquipmentError();
        taken = true;
    }
    void giveBack()
    {
        require(taken);
        taken = false;
        ++uses;
    }
    void maintain()
    {
        require(!taken);
        uses = 0;
    }
};
struct Appointment
{
    Car car;
    Slot slot;
    int bay{};
    bool cancelled = false;
    bool conflicts(const Appointment &other) const
    {
        return !cancelled && !other.cancelled &&
               (bay == other.bay || car.plate == other.car.plate) && slot.overlaps(other.slot);
    }
    void cancel(int today)
    {
        if (today > slot.day || cancelled)
            throw BookingError();
        cancelled = true;
    }
};
struct Calendar
{
    int opens{}, closes{};
    std::vector<Appointment> visits;
    void book(const Appointment &visit)
    {
        visit.slot.validate();
        require(visit.slot.start >= opens && visit.slot.end <= closes && !visit.cancelled);
        for (const auto &a : visits)
            if (a.conflicts(visit))
                throw BookingError();
        visits.push_back(visit);
    }
    int load(int day) const
    {
        int hours = 0;
        for (const auto &a : visits)
            if (!a.cancelled && a.slot.day == day)
                hours += a.slot.end - a.slot.start;
        return hours;
    }
};
struct Training
{
    std::string topic;
    int level{}, fee{};
    bool eligible(const Mechanic &m) const
    {
        return m.grade + 1 == level;
    }
    void certify(Mechanic &m, int budget) const
    {
        if (!eligible(m))
            throw SkillError();
        if (fee > budget)
            throw BudgetError();
        ++m.grade;
    }
};
struct Team
{
    Mechanic lead, helper;
    int bonus{};
    int payroll() const
    {
        return lead.pay() + helper.pay() + bonus;
    }
    void distribute(int level, int hours)
    {
        require(hours >= 2 && helper.hours + hours / 2 <= 8);
        lead.assign(level, hours - hours / 2);
        helper.assign(0, hours / 2);
    }
};
} // namespace workshop
