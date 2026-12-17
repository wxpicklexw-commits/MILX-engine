#include "milx/core/log.hpp"
#include <iostream>

namespace milx {
void Log::info(std::string_view message) {
    std::cout << "[INFO] " << message << '\n';
}
void Log::warning(std::string_view message) {
    std::cerr << "[WARN] " << message << '\n';
}
void Log::error(std::string_view message) {
    std::cerr << "[ERROR] " << message << '\n';
}
}
