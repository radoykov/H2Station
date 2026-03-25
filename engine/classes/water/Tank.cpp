#include "tank.h"

software::Tank::Tank() : debit(0) {
}

software::Tank::Tank(std::unique_ptr<softwareConfig::WaterStruct> s)
    : Base(std::move(s)), debit(0) {
}
