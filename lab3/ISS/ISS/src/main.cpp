#include "ConsoleApplication.h"
#include "StudentRegistry.h"

#include <iostream>

int main() {
    StudentRegistry registry;
    ConsoleApplication application(registry, std::cin, std::cout);
    application.run();
    return 0;
}
