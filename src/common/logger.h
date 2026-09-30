#pragma once
#include <string>
namespace lpm {
enum class LogLevel { Debug, Info, Warning, Error };
class Logger { public: static void init(); static void write(LogLevel, const std::string&); };
}
