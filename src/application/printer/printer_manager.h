#pragma once
#include "model/printer.h"
#include "infrastructure/cups/cups_client.h"
#include <vector>
namespace lpm {
class PrinterManager {
  CupsClient& cups_;
public:
  explicit PrinterManager(CupsClient& c):cups_(c){}
  std::vector<Printer> list_printers(){return cups_.get_printers();}
  bool set_default(const std::string& n){return cups_.set_default_printer(n);}
};
}
