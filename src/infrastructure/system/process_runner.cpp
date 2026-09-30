#include "infrastructure/system/process_runner.h"
#include <cstdlib>
namespace lpm { int ProcessRunner::run(const std::string& c){return std::system(c.c_str());} }
