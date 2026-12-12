#pragma once

#include "Bin.h"
#include "Delivery.h"
#include "Reservation.h"
#include "StockRequest.h"
#include <map>
#include <string>
#include <vector>

namespace workshop
{
class Warehouse
{
    std::map<std::string, Bin> bins;
    std::map<int, std::vector<Reservation>> reservations;

  public:
    void add(const Bin &bin);
    Bin &find(const std::string &sku);
    void receive(const Delivery &delivery);
    int reserve(const StockRequest &request);
    void close(int order, bool use);
    std::vector<std::string> reorderList() const;
};
} // namespace workshop
