#include "BookingError.h"

namespace workshop
{
BookingError::BookingError() : std::runtime_error("Время занято")
{
}
} // namespace workshop
