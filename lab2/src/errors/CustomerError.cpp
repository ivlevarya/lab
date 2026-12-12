#include "CustomerError.h"

namespace workshop
{
CustomerError::CustomerError() : std::runtime_error("Клиент не дал согласие")
{
}
} // namespace workshop
