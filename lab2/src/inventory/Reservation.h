#pragma once

#include "Bin.h"
#include "ReservationState.h"
#include "StockRequest.h"

namespace workshop
{
class Reservation//резерв запчастей под конкретный заказ
{
  public:
    StockRequest request;
    ReservationState state = ReservationState::Held;

    void check(const Bin &bin) const;//проверяет, что резерв ещё активен и артикул ячейки совпадает с артикулом заявки
    void cancel(Bin &bin);//снимает резерв через bin.release(...) и переводит его в состояние Released
    void consume(Bin &bin);//списывает детали через bin.use(...) и переводит резерв в состояние Used
};
} // namespace workshop
