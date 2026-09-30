#pragma once
#include "model/printer.h"
#include <vector>
#include <string>
namespace lpm {
class CupsClient {
public:
  std::vector<Printer> get_printers() const;
  bool set_default_printer(const std::string& name) const;
};
}
