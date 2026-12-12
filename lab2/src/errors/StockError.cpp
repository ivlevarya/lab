#include "StockError.h"

namespace workshop
{
StockError::StockError() : std::runtime_error("Недостаточно деталей")
{
}
} // namespace workshop
