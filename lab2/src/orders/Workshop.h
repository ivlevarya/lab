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
class Workshop//главный класс автомастерской. Он связывает календарь, ремонтный пост, механика, склад и заказы
{
    std::map<int, WorkOrder> orders;//хранит заказы по их номерам
    int nextId = 1;//задаёт номер следующего заказа
    Calendar calendar{8, 19, {}};//задаёт часы работы с 08:00 до 19:00 и пустой список записей
    Bay bay{1, {3500, 1, 365}};//создаёт пост № 1 с подъёмником на 3500 кг. Последний осмотр указан на 1-й день, интервал между осмотрами — 365 дней
    Mechanic mechanic{"Алекс", 3, 1000};//задаёт механика Алекса третьего разряда со ставкой 1000 рублей в час.
    const int breakHour = 13;//задаёт обед с 13:00 до 14:00.

  public:
    Warehouse stock;
    LaborRate rate{1000, 1600, 25};

    int book(const Intake &intake, const Slot &slot);//Проверяет, подходит ли время записи, добавляет заказ в календарь и возвращает его номер.
    WorkOrder &find(int id);//	Возвращает ссылку на заказ. Если номера нет, выбрасывает OrderError.
    void start(int id, int day);//	Передаёт заказу пост и смену механика для начала ремонта.
    void finish(int id, const RepairReport &report);//Передаёт заказу итоговый отчёт, пост и склад для завершения ремонта.
    void cancel(int id, int day);//	Отменяет заказ, освобождает запись в календаре и снимает резервы деталей.
    void maintainLift(int day);//Записывает день нового осмотра подъёмника, если пост свободен
    DayReport report(int day) const;//Собирает отчёт за день по календарю, завершённым ремонтам и платежам.
    std::vector<int> ordersFor(const std::string &plate) const;//	Возвращает номера заказов по госномеру машины.
};
} // namespace workshop
