#include "Vehicle.h"
#include "Test.h"
using namespace workshop;
void testVehicle()
{

    Customer a{"Anna", "1234567", 500};
    FAILS(CustomerError, a.approve(1));
    a.consent = true;
    FAILS(BudgetError, a.approve(501));
    a.approve(500);
    Car c{"AB", "Ford", 2010, 100};
    CHECK(c.age(2020) == 10);
    FAILS(MileageError, c.driveTo(99));
    Registration r{a, c, 3};
    CHECK(r.valid(3));
    r.transfer({"B", "7654321", 0});
    CHECK(r.owner.name == "B");
    Oil o{0, 100, 4};
    CHECK(o.due(c));
    FAILS(InputError, o.replace(c, 2));
    o.replace(c, 4);
    CHECK(!o.due(c));
    Inspection i{{180, 220, 4}, {20, 60, 2}, {1, 4, 2}};
    CHECK(i.faults() == 3);
    FAILS(SafetyError, i.allowTrip());
    CHECK(i.tire.inflate() == 40);
    CHECK(i.battery.recharge() == 48);
    i.brakes.replacePads(8);
    i.allowTrip();
    History h{c, {}, 10};
    h.record({c, 1, 80, "oil"});
    c.driveTo(110);
    CHECK(h.spent() == 80 && h.overdue(c));
}
