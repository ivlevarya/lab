#include "Reservation.h"
#include "errors/StockError.h"

namespace workshop
{
void Reservation::check(const Bin &bin) const
{
    if (state != ReservationState::Held || bin.part.sku != request.sku)
        throw StockError();
}

void Reservation::cancel(Bin &bin)
{
    check(bin);
    bin.release(request.quantity);
    state = ReservationState::Released;
}

void Reservation::consume(Bin &bin)
{
    check(bin);
    bin.use(request.quantity);
    state = ReservationState::Used;
}
} // namespace workshop
