#pragma once

#include "Part.h"

namespace workshop
{
class Bin
{
  public:
    Part part;
    int onHand{}, reserved{}, minimum{};

    void receive(int quantity);
    void hold(int quantity);
    void release(int quantity);
    void use(int quantity);
    bool needsMore() const;
};
} // namespace workshop
