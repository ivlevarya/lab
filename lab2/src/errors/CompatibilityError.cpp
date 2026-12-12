#include "CompatibilityError.h"

namespace workshop
{
CompatibilityError::CompatibilityError() : std::runtime_error("Деталь не подходит")
{
}
} // namespace workshop
