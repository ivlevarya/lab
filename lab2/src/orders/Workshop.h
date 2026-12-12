#pragma once

#include "DayReport.h"
#include "Intake.h"
#include "RepairReport.h"
#include "WorkOrder.h"
#include "inventory/Warehouse.h"
#include "schedule/Bay.h"
#include "schedule/Calendar.h"
#include "schedule/Mechanic.h"
#include "schedule/Slot.h"
#include "service/LaborRate.h"
#include <map>
#include <string>
#include <vector>

namespace workshop
{
class Workshop
{
    std::map<int, WorkOrder> orders;
    int nextId = 1;
    Calendar calendar{8, 19, {}};
    Bay bay{1, {3500, 1, 365}};
    Mechanic mechanic{"Алекс", 3, 1000};
    const int breakHour = 13;

  public:
    Warehouse stock;
    LaborRate rate{1000, 1600, 25};

    int book(const Intake &intake, const Slot &slot);
    WorkOrder &find(int id);
    void start(int id, int day);
    void finish(int id, const RepairReport &report);
    void cancel(int id, int day);
    void maintainLift(int day);
    DayReport report(int day) const;
    std::vector<int> ordersFor(const std::string &plate) const;
};
} // namespace workshop
