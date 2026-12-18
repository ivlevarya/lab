#pragma once

#include "Part.h"

namespace workshop
{
class SupplyLine
{
  public:
    Part part;
    int quantity{}, unitCost{};

    int total() const;
    void setQuantity(int newQuantity);
};
} // namespace workshop
