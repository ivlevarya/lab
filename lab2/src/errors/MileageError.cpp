#include "MileageError.h"

namespace workshop
{
MileageError::MileageError() : std::runtime_error("Пробег уменьшился")
{
}
} // namespace workshop
