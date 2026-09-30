#include "common/logger.h"
#include <iostream>
namespace lpm {
void Logger::init() {}
void Logger::write(LogLevel, const std::string& message) { std::clog << message << std::endl; }
}
