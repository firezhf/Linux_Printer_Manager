#pragma once
#include <string>
namespace lpm { struct PrintJob { int id{0}; std::string printer_name, title, state; int completed_pages{0}; }; }
