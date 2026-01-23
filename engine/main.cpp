#include <iostream>
#include "fuel/water.h"

int main() {
    std::cout << "Working..." << std::endl;
    const fuel::Water w;
    std::cout << w.getLevel();
}
