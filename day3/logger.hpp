#pragma once

#include <iostream>

enum class LogLevel {
    INFO,
    WARNING,
    ERROR,
};

std::string log_level_to_str(LogLevel level);

void log(LogLevel level, const std::string &msg);