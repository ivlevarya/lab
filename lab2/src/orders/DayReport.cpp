#include "DayReport.h"
#include "billing/PaymentMethod.h"

namespace workshop
{
void DayReport::summarize(const WorkOrder &order)
{
    const auto *invoice = order.billing();
    if (invoice)
    {
        cash += invoice->received(day, PaymentMethod::Cash);
        card += invoice->received(day, PaymentMethod::Card);
        if (order.completedOn(day))
            ++completed;
    }
}

long long DayReport::income() const
{
    return cash + card;
}
} // namespace workshop
