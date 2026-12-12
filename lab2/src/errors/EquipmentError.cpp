#include "EquipmentError.h"

namespace workshop
{
EquipmentError::EquipmentError() : std::runtime_error("Оборудование недоступно")
{
}
} // namespace workshop
