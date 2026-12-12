#include "Require.h"
#include "InputError.h"

namespace workshop
{
void require(bool condition)
{
    if (!condition)
        throw InputError();
}
} // namespace workshop
