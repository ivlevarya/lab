#pragma once

#include "Supplier.h"
#include "SupplyLine.h"

namespace workshop
{
struct Delivery
{
    Supplier supplier;
    SupplyLine line;
    int orderedDay{}, arrivedDay{};

    bool late() const;
    void validate() const;
};
} // namespace workshop
