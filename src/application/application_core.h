#pragma once
#include "application/printer/printer_manager.h"
#include "application/environment/environment_manager.h"
#include "application/driver/driver_manager.h"

namespace lpm {
class ApplicationCore {
  PrinterManager printer_; 
  EnvironmentManager environment_;
  DriverManager driver_;
  public:
    explicit ApplicationCore(CupsClient& c):printer_(c){}

    PrinterManager& printer_manager()
    {
      return printer_;
    }

    EnvironmentManager& environment_manager()
    {
      return environment_;
    }

    DriverManager& driver_manager()
    {
      return driver_;
    }

  };
}
