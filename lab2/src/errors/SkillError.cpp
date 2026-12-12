#include "SkillError.h"

namespace workshop
{
SkillError::SkillError() : std::runtime_error("Недостаточная квалификация")
{
}
} // namespace workshop
