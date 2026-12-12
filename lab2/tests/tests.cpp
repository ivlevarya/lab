#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "Console.h"
#include "billing/CashBook.h"
#include "billing/Invoice.h"
#include "billing/PaymentMethod.h"
#include "billing/Warranty.h"
#include "billing/WarrantyClaim.h"
#include "errors/BookingError.h"
#include "errors/BudgetError.h"
#include "errors/CompatibilityError.h"
#include "errors/CustomerError.h"
#include "errors/EquipmentError.h"
#include "errors/InputError.h"
#include "errors/MileageError.h"
#include "errors/OrderError.h"
#include "errors/PaymentError.h"
#include "errors/SafetyError.h"
#include "errors/SkillError.h"
#include "errors/StockError.h"
#include "errors/WarrantyError.h"
#include "inventory/Delivery.h"
#include "inventory/InventoryAudit.h"
#include "inventory/Part.h"
#include "inventory/Reservation.h"
#include "inventory/ReservationState.h"
#include "inventory/StockReturn.h"
#include "inventory/SupplyLine.h"
#include "inventory/Warehouse.h"
#include "orders/Intake.h"
#include "orders/OrderState.h"
#include "orders/Workshop.h"
#include "schedule/Appointment.h"
#include "schedule/Bay.h"
#include "schedule/Calendar.h"
#include "schedule/Mechanic.h"
#include "schedule/Shift.h"
#include "schedule/Slot.h"
#include "schedule/Team.h"
#include "schedule/Tool.h"
#include "schedule/Training.h"
#include "service/BrakeRepair.h"
#include "service/DiagnosticReport.h"
#include "service/Diagnostics.h"
#include "service/Discount.h"
#include "service/Estimate.h"
#include "service/LaborRate.h"
#include "service/OilChange.h"
#include "service/RoadTest.h"
#include "service/Service.h"
#include "service/TireService.h"
#include "vehicle/Car.h"
#include "vehicle/Customer.h"
#include "vehicle/History.h"
#include "vehicle/Inspection.h"
#include "vehicle/Oil.h"
#include "vehicle/Registration.h"
#include <sstream>

using namespace workshop;

TEST_CASE("Customer approval, vehicle inspection and service history", "[vehicle]")
{
    Customer customer{"Anna", "1234567", 500};
    REQUIRE_THROWS_AS(customer.approve(1), CustomerError);
    customer.consent = true;
    REQUIRE_THROWS_AS(customer.approve(501), BudgetError);
    customer.approve(500);

    Car car{"AB", "Ford", 2010, 100};
    REQUIRE(car.age(2020) == 10);
    REQUIRE_THROWS_AS(car.driveTo(99), MileageError);

    Registration registration{customer, car, 3};
    REQUIRE(registration.valid(3));
    registration.transfer({"B", "7654321", 0});
    REQUIRE(registration.owner.name == "B");

    Oil oil{0, 100, 4};
    REQUIRE(oil.due(car));
    REQUIRE_THROWS_AS(oil.replace(car, 2), InputError);
    oil.replace(car, 4);
    REQUIRE(!oil.due(car));

    Inspection inspection{{180, 220, 4}, {20, 60, 2}, {1, 4, 2}};
    REQUIRE(inspection.faults() == 3);
    REQUIRE_THROWS_AS(inspection.allowTrip(), SafetyError);
    REQUIRE(inspection.tire.inflate() == 40);
    REQUIRE(inspection.battery.recharge() == 48);
    inspection.brakes.replacePads(8);
    inspection.allowTrip();

    History history{car, {}, 10};
    history.record({car, 1, 80, "oil"});
    car.driveTo(110);
    REQUIRE(history.spent() == 80);
    REQUIRE(history.overdue(car));
}

TEST_CASE("Schedule conflicts, staff assignments and equipment availability", "[schedule]")
{
    Shift shift{{"John", 2, 10}, {2, 8, 17}, 12};
    REQUIRE(shift.covers({2, 8, 11}));
    REQUIRE(!shift.covers({2, 11, 13}));
    REQUIRE(shift.remaining() == 8);

    Training training{"electric", 3, 100};
    REQUIRE_THROWS_AS(training.certify(shift.worker, 50), BudgetError);
    training.certify(shift.worker, 100);
    REQUIRE_THROWS_AS(training.certify(shift.worker, 100), SkillError);

    Team team{shift.worker, {"Ann", 1, 5}, 10};
    REQUIRE_THROWS_AS(team.distribute(4, 4), SkillError);
    team.distribute(3, 4);
    REQUIRE(team.payroll() == 40);

    Bay bay{1, {2000, 1, 5}};
    REQUIRE_THROWS_AS(bay.occupy(1500, 6), EquipmentError);
    bay.lift.inspect(6);
    bay.occupy(1500, 6);
    bay.freeBay();
    REQUIRE(!bay.busy);

    Tool drill{"drill", 0, 1};
    drill.borrow();
    drill.giveBack();
    REQUIRE_THROWS_AS(drill.borrow(), EquipmentError);
    drill.maintain();
    REQUIRE(drill.uses == 0);

    Calendar calendar{8, 20, {}};
    Appointment visit{{"AB", "Ford", 2020, 0}, {1, 9, 11}, 1};
    calendar.book(visit);
    REQUIRE_THROWS_AS(calendar.book(visit), BookingError);
    REQUIRE_THROWS_AS(calendar.visits.front().cancel(2), BookingError);
    calendar.visits.front().cancel(1);
    calendar.book(visit);
    visit.slot = {1, 11, 12};
    calendar.book(visit);
    REQUIRE(calendar.load(1) == 3);
}

TEST_CASE("Part compatibility, reservations and stock changes", "[inventory]")
{
    Part filter{"OF", "Oil filter", "Ford", 100};
    Car ford{"A1", "Ford", 2020, 1200};
    Warehouse stock;
    stock.add({filter, 4, 0, 3});
    REQUIRE_THROWS_AS(stock.add({filter, 4, 0, 3}), InputError);
    REQUIRE_THROWS_AS(stock.find("missing"), StockError);
    SupplyLine line{filter, 1, 60};
    line.setQuantity(2);
    Delivery delivery{{"Parts", "12345", 2, 100}, line, 2, 5};
    REQUIRE(delivery.late());
    REQUIRE(line.total() == 120);
    stock.receive(delivery);
    REQUIRE(stock.find("OF").onHand == 6);
    REQUIRE_THROWS_AS(stock.reserve({{"B1", "BMW", 2020, 0}, "OF", 1, 1}), CompatibilityError);
    REQUIRE_THROWS_AS(stock.reserve({ford, "OF", 1, 7}), StockError);
    REQUIRE(stock.reserve({ford, "OF", 1, 4}) == 400);
    REQUIRE(stock.reorderList() == std::vector<std::string>{"OF"});
    REQUIRE_THROWS_AS(stock.reserve({ford, "OF", 1, 1}), StockError);
    stock.close(1, false);
    REQUIRE(stock.find("OF").reserved == 0);
    REQUIRE(stock.reorderList().empty());
    stock.reserve({ford, "OF", 2, 2});
    stock.close(2, true);
    stock.close(2, true);
    REQUIRE(stock.find("OF").onHand == 4);
    StockReturn returned{filter, 1, "unopened"};
    returned.putBack(stock.find("OF"));
    REQUIRE(returned.credit() == 100);
    InventoryAudit audit{"OF", 4, 7};
    REQUIRE(audit.discrepancy(stock.find("OF")) == -1);
    audit.reconcile(stock.find("OF"));
    REQUIRE(stock.find("OF").onHand == 4);
    Reservation used{{ford, "OF", 1, 1}, ReservationState::Used};
    REQUIRE_THROWS_AS(used.cancel(stock.find("OF")), StockError);
}

TEST_CASE("Polymorphic service quotes and safe road tests", "[service]")
{
    Car car{"A", "Ford", 2020, 20000};
    Inspection worn{{200, 220, 1}, {90, 60, 1}, {1, 3, 2}};
    Inspection good{{220, 220, 4}, {90, 60, 1}, {4, 4, 2}};
    LaborRate rate{100, 200, 50};
    OilChange oil{{0, 10000, 4}, 1, "5W-30"};
    BrakeRepair brakes{1, 1, true};
    BrakeRepair normalBrakes{1, 1, false};
    Diagnostics diagnostics{1, 2, 2};
    TireService tires{4, 2, "зима"};
    const Service *catalog[] = {&oil, &brakes, &diagnostics, &tires};
    Estimate estimate;
    for (const Service *service : catalog)
    {
        REQUIRE(service->recommended(worn, car));
        estimate.add(service->quote(rate, worn));
    }
    REQUIRE(normalBrakes.quote(rate, good).labor == 200);
    REQUIRE(diagnostics.quote(rate, good).hours == 1);
    REQUIRE(estimate.hours() == 7);
    REQUIRE(estimate.labor() == 1300);
    estimate.addParts(500);
    estimate.apply({10, 1000, 100});
    REQUIRE(estimate.total() == 1700);
    REQUIRE((Discount{10, 1000, 100}).deduction(500) == 0);
    Mechanic mechanic{"Kim", 2, 20};
    REQUIRE_THROWS_AS(estimate.assign(mechanic), SkillError);
    REQUIRE(mechanic.hours == 0);
    mechanic.grade = 3;
    estimate.assign(mechanic);
    REQUIRE(mechanic.hours == 7);
    REQUIRE_THROWS_AS(estimate.add(tires.quote(rate, worn)), InputError);
    DiagnosticReport report{worn, mechanic, 1};
    REQUIRE_THROWS_AS(report.clearForDelivery(), SafetyError);
    report.inspection = good;
    report.clearForDelivery();
    RoadTest test{car, worn, 5};
    REQUIRE_THROWS_AS(test.perform(), SafetyError);
    test.inspection = good;
    test.perform();
    test.confirm(car);
    REQUIRE(test.car.km == 20005);
}

TEST_CASE("Partial payments, cash reports and warranty claims", "[billing]")
{
    Invoice invoice{12, 1000, 4};
    REQUIRE_THROWS_AS(invoice.settlementDay(), PaymentError);
    REQUIRE_THROWS_AS(invoice.pay({11, 100, 4, PaymentMethod::Cash}), PaymentError);
    REQUIRE_THROWS_AS(invoice.pay({12, 1001, 4, PaymentMethod::Cash}), PaymentError);
    invoice.pay({12, 250, 5, PaymentMethod::Cash});
    REQUIRE_THROWS_AS(invoice.pay({12, 750, 4, PaymentMethod::Card}), PaymentError);
    invoice.pay({12, 750, 5, PaymentMethod::Card});
    REQUIRE(invoice.balance() == 0);
    REQUIRE(invoice.settlementDay() == 5);
    CashBook cash{{invoice}, {}, 100};
    cash.record({50, 5, "Cleaning"});
    cash.record({100, 6, "Lighting"});
    REQUIRE_THROWS_AS(cash.record({-1, 5, "bad"}), InputError);
    REQUIRE(cash.income(5, PaymentMethod::Card) == 750);
    REQUIRE(cash.cashAtClose(5) == 300);

    Car car{"A", "Ford", 2020, 100};
    Warranty warranty{car, 12, 5, 30, 500};
    car.driveTo(600);
    WarrantyClaim claim{warranty, car, 34, "noise"};
    REQUIRE(claim.remaining() == 1);
    REQUIRE(warranty.remaining(36) == 0);
    claim.day = 36;
    REQUIRE_THROWS_AS(claim.approve(), WarrantyError);
    claim.day = 5;
    claim.current.driveTo(601);
    REQUIRE_THROWS_AS(claim.approve(), WarrantyError);
}

TEST_CASE("Work order from booking through payment and release", "[workshop]")
{
    Workshop shop;
    Inspection good{{220, 220, 5}, {90, 60, 2}, {5, 5, 3}};
    Inspection bad{{200, 220, 1}, {20, 60, 5}, {1, 1, 3}};
    Intake intake{{"Anna", "1234567", 10000, true}, {"A1", "Ford", 2020, 100}, bad, 1500, "Oil"};
    shop.stock.add({{"OF", "Filter", "Ford", 100}, 4, 0, 2});
    const Slot slot{1, 9, 11};
    REQUIRE_THROWS_AS(shop.book(intake, {1, 12, 14}), BookingError);
    int id = shop.book(intake, slot);
    REQUIRE_THROWS_AS(shop.book(intake, slot), BookingError);
    REQUIRE_THROWS_AS(shop.find(99), OrderError);
    auto &order = shop.find(id);
    REQUIRE_THROWS_AS(order.approve(), InputError);
    REQUIRE_THROWS_AS(shop.start(id, 1), OrderError);
    OilChange oil{{0, 10000, 4}, 1, "5W-30"};
    order.quote(oil, shop.rate);
    REQUIRE(order.requestPart(shop.stock, "OF", 1) == 100);
    order.approve();
    REQUIRE_THROWS_AS(order.quote(oil, shop.rate), OrderError);
    REQUIRE_THROWS_AS(shop.start(id, 2), BookingError);
    shop.start(id, 1);
    REQUIRE_THROWS_AS(shop.maintainLift(1), EquipmentError);
    REQUIRE_THROWS_AS(shop.cancel(id, 1), OrderError);
    REQUIRE_THROWS_AS(shop.finish(id, {good, 99, 1, "changed"}), MileageError);
    REQUIRE_THROWS_AS(shop.finish(id, {bad, 101, 1, "changed"}), SafetyError);
    REQUIRE(order.status() == OrderState::Repairing);
    REQUIRE(shop.stock.find("OF").reserved == 1);
    shop.finish(id, {good, 101, 2, "changed"});
    REQUIRE(shop.stock.find("OF").onHand == 3);
    REQUIRE(order.balance() == 1100);
    order.pay(1000, 2, PaymentMethod::Card);
    REQUIRE_THROWS_AS(order.release(), PaymentError);
    order.pay(100, 2, PaymentMethod::Cash);
    REQUIRE(order.release().car.km == 101);
    REQUIRE(order.number() == id);
    REQUIRE(shop.ordersFor("A1") == std::vector<int>{id});
    REQUIRE(shop.report(2).income() == 1100);
    REQUIRE(shop.report(2).completed == 1);
    REQUIRE(shop.report(1).completed == 0);
    int cancelled = shop.book(intake, {1, 11, 12});
    shop.find(cancelled).requestPart(shop.stock, "OF", 1);
    shop.cancel(cancelled, 1);
    REQUIRE(shop.find(cancelled).status() == OrderState::Cancelled);
    REQUIRE(shop.report(1).bookedHours == 2);
    shop.maintainLift(2);
    REQUIRE(order.total() == 1100);
    REQUIRE(order.booking().start == 9);
}

TEST_CASE("Console menu handles a repair and rejects invalid input", "[console]")
{
    std::istringstream input(
        "oops\n15\n1\nАнна\n1234567\n5000\n1\nA1\nFord\n2020\n10000\n1500\nМасло\n"
        "220 5 90 1 6 5\n1\n9\n11\n"
        "2\n1\n1\n3\n1\nFILTER\n1\n4\n1\n5\n1\n1\n"
        "6\n1\n1\n10000\nМасло заменено\n220 5 90 1 6 5\n"
        "7\n1\n1\n1500\n2\n8\n1\n10\n1\n11\nA1\n12\n2\n9\n1\n1\n0\n");
    std::ostringstream output;
    runMenu(input, output);
    const auto text = output.str();
    REQUIRE(text.find("Создан заказ №1") != std::string::npos);
    REQUIRE(text.find("Ремонт завершён. К оплате 1500") != std::string::npos);
    REQUIRE(text.find("Остаток 0 руб.") != std::string::npos);
    REQUIRE(text.find("Автомобиль выдан. Гарантия 30 дней или 1000 км.") != std::string::npos);
    REQUIRE(text.find("оплачено 1500 руб.") != std::string::npos);
    REQUIRE(text.find("Заказы автомобиля 1") != std::string::npos);
    REQUIRE(text.find("Подъёмник проверен") != std::string::npos);
    REQUIRE(text.find("Ошибка. Некорректные данные") != std::string::npos);
    REQUIRE(text.find("Ошибка. Недопустимый этап заказа") != std::string::npos);

    std::istringstream eof("1\nАнна\n");
    std::ostringstream partial;
    runMenu(eof, partial);
    REQUIRE(partial.str().find("Создан заказ") == std::string::npos);
}
