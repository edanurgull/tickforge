#include "tickforge/add.hpp"
#include <cassert>
#include <iostream>

int main() {
    assert(tickforge::add(2, 3) == 5);
    std::cout << "Tebrikler! Tum testler basariyla gecti.\n";
    return 0;
}
