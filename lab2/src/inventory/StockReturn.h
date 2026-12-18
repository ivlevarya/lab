#pragma once

#include "Bin.h"
#include "Part.h"
#include <string>

namespace workshop
{
class StockReturn//возврат запчастей на склад
{
  public:
    Part part;//какую деталь возвращают
    int quantity{};//сколько штук возвращают
    std::string reason;//причина возврата, например "Не понадобилась при ремонте"

    void putBack(Bin &bin) const;//проверяет, что причина указана и артикул детали совпадает с артикулом ячейки. Затем вызывает bin.receive(quantity), чтобы пополнить остаток
    int credit() const;//рассчитывает стоимость возвращённых деталей по формуле
};
} // namespace workshop
