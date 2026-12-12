#include "SafetyError.h"

namespace workshop
{
SafetyError::SafetyError() : std::runtime_error("Небезопасное состояние автомобиля")
{
}
} // namespace workshop
