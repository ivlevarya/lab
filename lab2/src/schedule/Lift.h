#pragma once

namespace workshop
{
class Lift//автомобильный подъёмник
{
  public:
    int capacity{};//максимальная масса автомобиля в килограммах 
    int lastCheck{};//номер дня последнего осмотра.
    int interval{};//сколько дней действует осмотр
    bool ready(int weight, int day) const;//проверяет, что масса положительная и не превышает capacity, а день находится в пределах срока осмотра
    void inspect(int day);//записывает день нового осмотра в lastCheck
};
} // namespace workshop
