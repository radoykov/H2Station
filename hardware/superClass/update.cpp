#include "update.h"

update::Update::Update() : time(std::chrono::milliseconds(0)) {
}

update::Update::~Update() {
}

void update::Update::initUpdate(std::chrono::milliseconds time) {
    this->time = time;
}

std::chrono::milliseconds update::Update::getUpdateTime() {
    return this->time;
}
