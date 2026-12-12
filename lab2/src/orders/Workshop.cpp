#include "Workshop.h"
#include "errors/BookingError.h"
#include "errors/EquipmentError.h"
#include "errors/OrderError.h"
#include "errors/Require.h"
#include "schedule/Shift.h"

namespace workshop
{
int Workshop::book(const Intake &intake, const Slot &slot)
{
    require(nextId <= 1000000 && slot.day <= 1000000);
    slot.validate();
    const Shift shift{mechanic, {slot.day, calendar.opens, calendar.closes}, breakHour};
    if (!shift.covers(slot) || calendar.load(slot.day) + slot.end - slot.start > 8)
        throw BookingError();
    calendar.book(intake.visit(slot, bay));
    orders.emplace(nextId, WorkOrder{nextId, intake, slot});
    return nextId++;
}

WorkOrder &Workshop::find(int id)
{
    const auto found = orders.find(id);
    if (found == orders.end())
        throw OrderError();
    return found->second;
}

void Workshop::start(int id, int day)
{
    auto &order = find(id);
    order.start(bay, {mechanic, {day, calendar.opens, calendar.closes}, breakHour}, day);
}

void Workshop::finish(int id, const RepairReport &report)
{
    find(id).finish(report, bay, stock);
}

void Workshop::cancel(int id, int day)
{
    find(id).cancel(calendar, stock, day);
}

void Workshop::maintainLift(int day)
{
    if (bay.busy)
        throw EquipmentError();
    bay.lift.inspect(day);
}

DayReport Workshop::report(int day) const
{
    require(day > 0);
    DayReport report{day, calendar.load(day), 0, 0, 0};
    for (const auto &entry : orders)
        report.summarize(entry.second);
    return report;
}

std::vector<int> Workshop::ordersFor(const std::string &plate) const
{
    std::vector<int> ids;
    for (const auto &entry : orders)
        if (entry.second.car().plate == plate)
            ids.push_back(entry.first);
    return ids;
}
} // namespace workshop
