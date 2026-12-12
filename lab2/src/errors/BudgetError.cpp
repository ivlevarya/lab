#include "BudgetError.h"

namespace workshop
{
BudgetError::BudgetError() : std::runtime_error("Превышен бюджет")
{
}
} // namespace workshop
