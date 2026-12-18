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
class Warehouse//склад мастерской
{
    std::map<std::string, Bin> bins;//хранит ячейки по артикулу
    std::map<int, std::vector<Reservation>> reservations;//хранит резервы по номеру заказа

  public:
    void add(const Bin &bin);//Добавляет ячейку для нового артикула.
    Bin &find(const std::string &sku);//Возвращает ссылку на ячейку. Если артикула нет, выбрасывает StockError.
    void receive(const Delivery &delivery);//Проверяет поставку и увеличивает остаток в нужной ячейке.
    int reserve(const StockRequest &request);//Откладывает детали под заказ и возвращает их стоимость.
    void close(int order, bool use);//Закрывает все резервы заказа. При use = true списывает детали, при false снова делает их доступными.
    std::vector<std::string> reorderList() const;//Возвращает артикулы, у которых свободный остаток ниже минимума.
};
} // namespace workshop
