#include "Part.h"
#include "errors/CompatibilityError.h"
#include "errors/Require.h"

namespace workshop
{
void Part::validate() const
{
    require(!sku.empty() && !name.empty() && !model.empty() && price > 0 && price <= 1000000);
}

void Part::checkFit(const Car &car) const
{
    if (model != "*" && model != car.model)
        throw CompatibilityError();
}
} // namespace workshop
