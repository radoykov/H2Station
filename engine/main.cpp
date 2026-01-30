#include <iostream>
#include "initialSetup/createStation/createStation.h"

int main() {
    auto station = createStation();
    std::cout << station->getSth();
    return 0;
}
