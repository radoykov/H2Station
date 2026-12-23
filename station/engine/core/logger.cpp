#include "logger.h"
#include <spdlog/sinks/stdout_color_sinks.h>

namespace core::log {

std::shared_ptr<spdlog::logger> &engine() {
    static auto logger = [] {
        auto l = spdlog::stdout_color_mt("H2Engine");
        l->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] [%n] %v");
        return l;
    }();
    return logger;
}

} // namespace core::log
