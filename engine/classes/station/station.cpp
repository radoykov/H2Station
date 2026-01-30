#include "station.h"

software::Station::Station() : stacks{} {
}

software::Station::Station(std::vector<std::unique_ptr<software::Stack> > arr)
    : stacks(std::move(arr)) {
}

int software::Station::getSth() {
    return stacks.size();
}
