#pragma once
#include "privilege/dbus_client.h"
namespace lpm { class PrivilegeClient { DBusClient dbus_; public: bool execute(const std::string& x){return dbus_.call(x);} }; }
