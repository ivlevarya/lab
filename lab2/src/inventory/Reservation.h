#pragma once

#include "Bin.h"
#include "ReservationState.h"
#include "StockRequest.h"

namespace workshop
{
class Reservation
{
  public:
    StockRequest request;
    ReservationState state = ReservationState::Held;

    void check(const Bin &bin) const;
    void cancel(Bin &bin);
    void consume(Bin &bin);
};
} // namespace workshop
