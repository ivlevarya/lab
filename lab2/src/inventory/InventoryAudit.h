#pragma once

#include "Bin.h"
#include <string>

namespace workshop
{
struct InventoryAudit
{
    std::string sku;
    int counted{}, day{};

    int discrepancy(const Bin &bin) const;
    void reconcile(Bin &bin) const;
};
} // namespace workshop
