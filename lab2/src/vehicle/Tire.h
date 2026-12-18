#pragma once

namespace workshop
{
class Tire
{
  public:
    int pressure{};//текущее давление в кПа
    int target{};//рекомендуемое давление в кПа
    int tread{};//глубина протектора в мм
    bool safe() const;//возвращает true, если протектор не мельче 2 мм, а давление отличается от нормы максимум на 10 кПа в любую сторону
    int inflate();//устанавливает pressure равным target и возвращает, на сколько кПа поднялось давление
};
} // namespace workshop
