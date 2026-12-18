#pragma once

namespace workshop
{
class Brakes
{
  public:
    int front{};//толщина передних тормозных колодок
    int rear{};//толщина задних тормозных колодок
    int minimum{};//минимально допустимая толщина
    bool worn() const;//возвращает true, если хотя бы одна толщина меньше minimum
    void replacePads(int thickness);//записывает толщину новых колодок thickness в оба поля, front и rear
};
} // namespace workshop
