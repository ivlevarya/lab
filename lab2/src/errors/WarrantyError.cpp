#include "WarrantyError.h"

namespace workshop
{
WarrantyError::WarrantyError() : std::runtime_error("Гарантия недействительна")
{
}
} // namespace workshop
