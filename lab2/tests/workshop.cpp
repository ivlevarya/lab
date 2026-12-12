#include "Workshop.h"
#include "Test.h"
using namespace workshop;
void testWorkshop()
{

    Workshop shop;
    Inspection good{{220, 220, 5}, {90, 60, 2}, {5, 5, 3}};
    Inspection bad{{200, 220, 1}, {20, 60, 5}, {1, 1, 3}};
    Intake intake{{"Anna", "1234567", 10000, true}, {"A1", "Ford", 2020, 100}, bad, 1500, "Oil"};
    shop.stock.add({{"OF", "Filter", "Ford", 100}, 4, 0, 2});
    const Slot slot{1, 9, 11};
    FAILS(BookingError, shop.book(intake, {1, 12, 14}));
    int id = shop.book(intake, slot);
    FAILS(BookingError, shop.book(intake, slot));
    FAILS(OrderError, shop.find(99));
    auto &order = shop.find(id);
    FAILS(InputError, order.approve());
    FAILS(OrderError, shop.start(id, 1));
    OilChange oil{{0, 10000, 4}, 1, "5W-30"};
    order.quote(oil, shop.rate);
    CHECK(order.requestPart(shop.stock, "OF", 1) == 100);
    order.approve();
    FAILS(OrderError, order.quote(oil, shop.rate));
    FAILS(BookingError, shop.start(id, 2));
    shop.start(id, 1);
    FAILS(EquipmentError, shop.maintainLift(1));
    FAILS(OrderError, shop.cancel(id, 1));
    FAILS(MileageError, shop.finish(id, {good, 99, 1, "changed"}));
    FAILS(SafetyError, shop.finish(id, {bad, 101, 1, "changed"}));
    CHECK(order.status() == OrderState::Repairing && shop.stock.find("OF").reserved == 1);
    shop.finish(id, {good, 101, 2, "changed"});
    CHECK(shop.stock.find("OF").onHand == 3 && order.balance() == 1100);
    order.pay(1000, 2, PaymentMethod::Card);
    FAILS(PaymentError, order.release());
    order.pay(100, 2, PaymentMethod::Cash);
    CHECK(order.release().car.km == 101 && order.number() == id);
    CHECK(shop.ordersFor("A1") == std::vector<int>{id});
    CHECK(shop.report(2).income() == 1100 && shop.report(2).completed == 1 &&
          shop.report(1).completed == 0);
    int cancelled = shop.book(intake, {1, 11, 12});
    shop.find(cancelled).requestPart(shop.stock, "OF", 1);
    shop.cancel(cancelled, 1);
    CHECK(shop.find(cancelled).status() == OrderState::Cancelled &&
          shop.report(1).bookedHours == 2);
    shop.maintainLift(2);
    CHECK(order.total() == 1100 && order.booking().start == 9);
}
