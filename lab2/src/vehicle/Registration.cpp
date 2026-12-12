#include "Registration.h"

namespace workshop
{
bool Registration::valid(int day) const
{
    return !car.plate.empty() && day <= expires;
}

void Registration::transfer(const Customer &buyer)
{
    buyer.validate();
    owner = buyer;
}
} // namespace workshop
