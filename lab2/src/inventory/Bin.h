#pragma once

#include "Part.h"

namespace workshop
{
class Bin//складская ячейка для одного вида запчастей
{
  public:
    Part part;//какая деталь хранится в ячейке
    int onHand{};//сколько деталей физически лежит на складе, включая резерв
    int reserved{};//сколько из них уже отложено под заказы
    int minimum{};//минимальный запас свободных деталей

    void receive(int quantity);//Принимает поставку и увеличивает onHand
    void hold(int quantity);//Увеличивает reserved. Если свободных деталей не хватает, выбрасывает StockError
    void release(int quantity);//Снимает резерв.Детали снова доступны для других заказов.
    void use(int quantity);//Списывает зарезервированные детали после использования. Уменьшает и reserved, и onHand.
    bool needsMore() const;//Возвращает true, если свободных деталей меньше minimum.
};
} // namespace workshop
