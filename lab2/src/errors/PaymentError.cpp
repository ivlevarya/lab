#include "PaymentError.h"

namespace workshop
{
PaymentError::PaymentError() : std::runtime_error("Неверная сумма платежа")
{
}
} // namespace workshop
