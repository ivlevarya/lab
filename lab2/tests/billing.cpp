#include "Billing.h"
#include "Test.h"
using namespace workshop;
void testBilling()
{

    Invoice invoice{12, 1000, 4};
    FAILS(PaymentError, invoice.settlementDay());
    FAILS(PaymentError, invoice.pay({11, 100, 4, PaymentMethod::Cash}));
    FAILS(PaymentError, invoice.pay({12, 1001, 4, PaymentMethod::Cash}));
    invoice.pay({12, 250, 5, PaymentMethod::Cash});
    FAILS(PaymentError, invoice.pay({12, 750, 4, PaymentMethod::Card}));
    invoice.pay({12, 750, 5, PaymentMethod::Card});
    CHECK(invoice.balance() == 0 && invoice.settlementDay() == 5);
    CashBook cash{{invoice}, {}, 100};
    cash.record({50, 5, "Cleaning"});
    cash.record({100, 6, "Lighting"});
    FAILS(InputError, cash.record({-1, 5, "bad"}));
    CHECK(cash.income(5, PaymentMethod::Card) == 750 && cash.cashAtClose(5) == 300);
    Car car{"A", "Ford", 2020, 100};
    Warranty warranty{car, 12, 5, 30, 500};
    car.driveTo(600);
    WarrantyClaim claim{warranty, car, 34, "noise"};
    CHECK(claim.remaining() == 1 && warranty.remaining(36) == 0);
    claim.day = 36;
    FAILS(WarrantyError, claim.approve());
    claim.day = 5;
    claim.current.driveTo(601);
    FAILS(WarrantyError, claim.approve());
}
