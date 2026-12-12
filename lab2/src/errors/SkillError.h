#pragma once

#include <stdexcept>

namespace workshop
{
class SkillError : public std::runtime_error
{
  public:
    SkillError();
};
} // namespace workshop
