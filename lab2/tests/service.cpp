#include "Service.h"
#include "Test.h"
using namespace workshop;
void testService()
{

    Car c{"A", "Ford", 2020, 20000};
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
        CHECK(service->recommended(worn, c));
        estimate.add(service->quote(rate, worn));
    }
    CHECK(normalBrakes.quote(rate, good).labor == 200);
    CHECK(diagnostics.quote(rate, good).hours == 1);
    CHECK(estimate.hours() == 7 && estimate.labor() == 1300);
    estimate.addParts(500);
    estimate.apply({10, 1000, 100});
    CHECK(estimate.total() == 1700);
    CHECK((Discount{10, 1000, 100}).deduction(500) == 0);
    Mechanic mechanic{"Kim", 2, 20};
    FAILS(SkillError, estimate.assign(mechanic));
    CHECK(mechanic.hours == 0);
    mechanic.grade = 3;
    estimate.assign(mechanic);
    CHECK(mechanic.hours == 7);
    FAILS(InputError, estimate.add(tires.quote(rate, worn)));
    DiagnosticReport report{worn, mechanic, 1};
    FAILS(SafetyError, report.clearForDelivery());
    report.inspection = good;
    report.clearForDelivery();
    RoadTest test{c, worn, 5};
    FAILS(SafetyError, test.perform());
    test.inspection = good;
    test.perform();
    test.confirm(c);
    CHECK(test.car.km == 20005);
}
