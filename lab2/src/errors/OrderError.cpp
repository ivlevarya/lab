#include "OrderError.h"

namespace workshop
{
OrderError::OrderError() : std::runtime_error("Недопустимый этап заказа")
{
}
} // namespace workshop
