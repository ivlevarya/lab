#pragma once

#include "Intake.h"
#include "OrderState.h"
#include "RepairReport.h"
#include "billing/Invoice.h"
#include "billing/PaymentMethod.h"
#include "billing/Warranty.h"
#include "inventory/Warehouse.h"
#include "schedule/Bay.h"
#include "schedule/Calendar.h"
#include "schedule/Shift.h"
#include "schedule/Slot.h"
#include "service/Estimate.h"
#include "service/LaborRate.h"
#include "service/Service.h"
#include "vehicle/Car.h"
#include "vehicle/ServiceRecord.h"
#include <memory>
#include <string>

namespace workshop
{
class WorkOrder
{
    int id{};
    Intake intake;
    Slot slot;
    Estimate estimate;
    OrderState state = OrderState::Draft;
    std::unique_ptr<Invoice> invoice;
    std::unique_ptr<ServiceRecord> serviceRecord;

  public:
    WorkOrder(int id, const Intake &intake, const Slot &slot);
    void expect(OrderState expected) const;
    void quote(const Service &service, const LaborRate &rate);
    int requestPart(Warehouse &stock, const std::string &sku, int quantity);
    void approve();
    void start(Bay &bay, Shift shift, int day);
    void finish(const RepairReport &report, Bay &bay, Warehouse &stock);
    void pay(int amount, int day, PaymentMethod method);
    Warranty release();
    void cancel(Calendar &calendar, Warehouse &stock, int today);

    int number() const;
    OrderState status() const;
    const Car &car() const;
    const Slot &booking() const;
    int total() const;
    int balance() const;
    bool completedOn(int day) const;
    const Invoice *billing() const;
};
} // namespace workshop
