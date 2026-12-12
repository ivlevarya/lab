#include "Console.h"
#include "Test.h"
#include <sstream>
using namespace workshop;
void testConsole()
{
    std::istringstream input(
        "oops\n15\n1\nАнна\n1234567\n5000\n1\nA1\nFord\n2020\n10000\n1500\nМасло\n"
        "220 5 90 1 6 5\n1\n9\n11\n"
        "2\n1\n1\n3\n1\nFILTER\n1\n4\n1\n5\n1\n1\n"
        "6\n1\n1\n10000\nМасло заменено\n220 5 90 1 6 5\n"
        "7\n1\n1\n1500\n2\n8\n1\n10\n1\n11\nA1\n12\n2\n9\n1\n1\n0\n");
    std::ostringstream output;
    runMenu(input, output);
    const auto text = output.str();
    CHECK(text.find("Создан заказ №1") != std::string::npos);
    CHECK(text.find("Ремонт завершён. К оплате 1500") != std::string::npos);
    CHECK(text.find("Остаток 0 руб.") != std::string::npos);
    CHECK(text.find("Автомобиль выдан. Гарантия 30 дней или 1000 км.") != std::string::npos);
    CHECK(text.find("оплачено 1500 руб.") != std::string::npos);
    CHECK(text.find("Заказы автомобиля 1") != std::string::npos);
    CHECK(text.find("Подъёмник проверен") != std::string::npos);
    CHECK(text.find("Ошибка. Некорректные данные") != std::string::npos);
    CHECK(text.find("Ошибка. Недопустимый этап заказа") != std::string::npos);

    std::istringstream eof("1\nАнна\n");
    std::ostringstream partial;
    runMenu(eof, partial);
    CHECK(partial.str().find("Создан заказ") == std::string::npos);
}
