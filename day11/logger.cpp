#include <iostream>
#include <cassert>
#include "logger.hpp"

std::string log_level_to_str(LogLevel level) {
    if (level == LogLevel::INFO) return "INFO   ";
    if (level == LogLevel::WARNING) return "WARNING";
    if (level == LogLevel::ERROR) return "ERROR  ";
    assert(false);
}

void log(LogLevel level, const std::string &msg) {
    std::printf("[%s]: %s\n", log_level_to_str(level).data(), msg.data());
}