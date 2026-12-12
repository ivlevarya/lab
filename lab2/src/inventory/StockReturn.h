#pragma once

#include "Bin.h"
#include "Part.h"
#include <string>

namespace workshop
{
struct StockReturn
{
    Part part;
    int quantity{};
    std::string reason;

    void putBack(Bin &bin) const;
    int credit() const;
};
} // namespace workshop
