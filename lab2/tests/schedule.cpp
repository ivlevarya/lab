#include "Schedule.h"
#include "Test.h"
using namespace workshop;
void testSchedule()
{

    Shift s{{"John", 2, 10}, {2, 8, 17}, 12};
    CHECK(s.covers({2, 8, 11}) && !s.covers({2, 11, 13}) && s.remaining() == 8);
    Training t{"electric", 3, 100};
    FAILS(BudgetError, t.certify(s.worker, 50));
    t.certify(s.worker, 100);
    FAILS(SkillError, t.certify(s.worker, 100));
    Team team{s.worker, {"Ann", 1, 5}, 10};
    FAILS(SkillError, team.distribute(4, 4));
    team.distribute(3, 4);
    CHECK(team.payroll() == 40);
    Bay bay{1, {2000, 1, 5}};
    FAILS(EquipmentError, bay.occupy(1500, 6));
    bay.lift.inspect(6);
    bay.occupy(1500, 6);
    bay.freeBay();
    CHECK(!bay.busy);
    Tool drill{"drill", 0, 1};
    drill.borrow();
    drill.giveBack();
    FAILS(EquipmentError, drill.borrow());
    drill.maintain();
    CHECK(drill.uses == 0);
    Calendar cal{8, 20, {}};
    Appointment a{{"AB", "Ford", 2020, 0}, {1, 9, 11}, 1};
    cal.book(a);
    FAILS(BookingError, cal.book(a));
    FAILS(BookingError, cal.visits.front().cancel(2));
    cal.visits.front().cancel(1);
    cal.book(a);
    a.slot = {1, 11, 12};
    cal.book(a);
    CHECK(cal.load(1) == 3);
}
