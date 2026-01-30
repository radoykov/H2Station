#include "crucial.h"

exceptions::Crucial::Crucial() {
}

exceptions::Crucial::Crucial(const std::string &msg)
    : message(msg) {
}

const char * exceptions::Crucial::what() const noexcept { return this->message.c_str(); }
