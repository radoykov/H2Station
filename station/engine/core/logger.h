#pragma once
#include <spdlog/spdlog.h>
#include <memory>

namespace core::log {

/** @brief The one "H2Engine" logger every call below writes to. */
std::shared_ptr<spdlog::logger> &engine();

// The level functions are templates (compile-time checked format strings), so
// their bodies have to stay in the header.

template<typename... Args>
void info(spdlog::format_string_t<Args...> fmt, Args &&...args) {
    engine()->info(fmt, std::forward<Args>(args)...);
}

template<typename... Args>
void warn(spdlog::format_string_t<Args...> fmt, Args &&...args) {
    engine()->warn(fmt, std::forward<Args>(args)...);
}

template<typename... Args>
void error(spdlog::format_string_t<Args...> fmt, Args &&...args) {
    engine()->error(fmt, std::forward<Args>(args)...);
}

template<typename... Args>
void critical(spdlog::format_string_t<Args...> fmt, Args &&...args) {
    engine()->critical(fmt, std::forward<Args>(args)...);
}

} // namespace core::log
