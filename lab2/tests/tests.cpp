#include <iostream>
#include <string>
void testVehicle();
void testSchedule();
void testInventory();
void testService();
void testBilling();
void testWorkshop();
void testConsole();

int main(int argc, char **argv)
{
    const struct
    {
        const char *name;
        void (*run)();
    } suites[] = {
        {"vehicle", testVehicle}, {"schedule", testSchedule}, {"inventory", testInventory},
        {"service", testService}, {"billing", testBilling},   {"workshop", testWorkshop},
        {"console", testConsole},
    };
    if (argc != 2)
        return 2;
    for (const auto &suite : suites)
    {
        if (std::string(argv[1]) != suite.name)
            continue;
        try
        {
            suite.run();
            return 0;
        }
        catch (const std::exception &error)
        {
            std::cerr << error.what() << '\n';
            return 1;
        }
    }
    return 2;
}
