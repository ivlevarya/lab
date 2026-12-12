#include "Brakes.h"
#include "errors/Require.h"
#include <algorithm>

namespace workshop
{
bool Brakes::worn() const
{
    return std::min(front, rear) < minimum;
}

void Brakes::replacePads(int thickness)
{
    require(thickness >= minimum);
    front = rear = thickness;
}
} // namespace workshop
