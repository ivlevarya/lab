#include "Customer.h"
#include "errors/BudgetError.h"
#include "errors/CustomerError.h"
#include "errors/Require.h"

namespace workshop
{
void Customer::validate() const
{
    require(!name.empty() && phone.size() >= 7 &&
            phone.find_first_not_of("0123456789") == std::string::npos && limit >= 0);
}

void Customer::approve(int amount) const
{
    validate();
    if (!consent)
        throw CustomerError();
    if (amount > limit)
        throw BudgetError();
}
} // namespace workshop
