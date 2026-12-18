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
class WorkOrder//заказ-наряд на ремонт. Он связывает запись клиента, смету, склад, ремонтный пост и оплату
{
    int id{};//номер заказа
    Intake intake;//данные приёмки
    Slot slot;//время записи
    Estimate estimate;
    OrderState state = OrderState::Draft;//Новый заказ начинает работу в состоянии Draft
    std::unique_ptr<Invoice> invoice;
    std::unique_ptr<ServiceRecord> serviceRecord;

  public:
    WorkOrder(int id, const Intake &intake, const Slot &slot);
    void expect(OrderState expected) const;//Проверяет текущее состояние заказа. Если состояние другое, выбрасывает OrderError.
    void quote(const Service &service, const LaborRate &rate);//В черновике рассчитывает стоимость услуги и добавляет работу в смету. Конкретный расчёт выполняет виртуальный метод service.quote(...)
    int requestPart(Warehouse &stock, const std::string &sku, int quantity);//Резервирует детали на складе, добавляет их стоимость в смету и возвращает её.
    void approve();//Проверяет, что в смете есть работы, они помещаются во время записи, а клиент согласен с суммой. Переводит заказ в Approved.
    void start(Bay &bay, Shift shift, int day);//Проверяет день записи, смену, квалификацию механика и доступность поста. Занимает пост и переводит заказ в Repairing.
    void finish(const RepairReport &report, Bay &bay, Warehouse &stock);//Проверяет отчёт, списывает зарезервированные детали, освобождает пост и создаёт счёт и запись об обслуживании. Заказ переходит в Completed.
    void pay(int amount, int day, PaymentMethod method);//Принимает платёж по завершённому ремонту. Счёт можно оплатить частями.
    Warranty release();//После полной оплаты выдаёт автомобиль, переводит заказ в Released и возвращает гарантию.
    void cancel(Calendar &calendar, Warehouse &stock, int today);//Отменяет черновик или согласованный заказ, освобождает запись в календаре и снимает резервы деталей.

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
