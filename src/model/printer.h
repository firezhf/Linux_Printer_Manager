#pragma once
#include <string>
namespace lpm {
struct Printer {
  std::string name, make_model, device_uri, state;
  bool is_default{false};
};
}
