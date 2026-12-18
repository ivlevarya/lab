#pragma once

#include "Bin.h"
#include <string>

namespace workshop
{
class InventoryAudit//сверка остатков на складе. Он помогает сравнить количество деталей в учёте с тем, что фактически лежит в ячейке
{
  public:
    std::string sku;//артикул проверяемой детали
    int counted{};//сколько деталей насчитали вручную
    int day{};//порядковый номер дня, когда провели сверку

    int discrepancy(const Bin &bin) const;//возвращает разницу counted - bin.onHand.Если в учёте 10 деталей, а на складе нашли 8, метод вернёт - 2
    void reconcile(Bin &bin) const;//применяет эту разницу к bin.onHand
};
} // namespace workshop
