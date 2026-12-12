#pragma once

#include "Part.h"

namespace workshop
{
struct SupplyLine
{
    Part part;
    int quantity{}, unitCost{};

    int total() const;
    void setQuantity(int newQuantity);
};
} // namespace workshop
