#include "InputError.h"

namespace workshop
{
InputError::InputError() : std::runtime_error("Некорректные данные")
{
}
} // namespace workshop
