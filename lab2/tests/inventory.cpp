#include "Inventory.h"
#include "Test.h"
using namespace workshop;
void testInventory()
{

    Part filter{"OF", "Oil filter", "Ford", 100};
    Car ford{"A1", "Ford", 2020, 1200};
    Warehouse stock;
    stock.add({filter, 4, 0, 3});
    FAILS(InputError, stock.add({filter, 4, 0, 3}));
    FAILS(StockError, stock.find("missing"));
    SupplyLine line{filter, 1, 60};
    line.setQuantity(2);
    Delivery delivery{{"Parts", "12345", 2, 100}, line, 2, 5};
    CHECK(delivery.late() && line.total() == 120);
    stock.receive(delivery);
    CHECK(stock.find("OF").onHand == 6);
    FAILS(CompatibilityError, stock.reserve({{"B1", "BMW", 2020, 0}, "OF", 1, 1}));
    FAILS(StockError, stock.reserve({ford, "OF", 1, 7}));
    CHECK(stock.reserve({ford, "OF", 1, 4}) == 400);
    CHECK(stock.reorderList() == std::vector<std::string>{"OF"});
    FAILS(StockError, stock.reserve({ford, "OF", 1, 1}));
    stock.close(1, false);
    CHECK(stock.find("OF").reserved == 0 && stock.reorderList().empty());
    stock.reserve({ford, "OF", 2, 2});
    stock.close(2, true);
    stock.close(2, true);
    CHECK(stock.find("OF").onHand == 4);
    StockReturn returned{filter, 1, "unopened"};
    returned.putBack(stock.find("OF"));
    CHECK(returned.credit() == 100);
    InventoryAudit audit{"OF", 4, 7};
    CHECK(audit.discrepancy(stock.find("OF")) == -1);
    audit.reconcile(stock.find("OF"));
    CHECK(stock.find("OF").onHand == 4);
    Reservation used{{ford, "OF", 1, 1}, 100, ReservationState::Used};
    FAILS(StockError, used.cancel(stock.find("OF")));
}
