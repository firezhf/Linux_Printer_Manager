#pragma once
#include <gtk/gtk.h>
#include <memory>
#include "application/application_core.h"
#include "infrastructure/cups/cups_client.h"
namespace lpm {
class Application
{
    std::unique_ptr<CupsClient> cups_;
    std::unique_ptr<ApplicationCore> core_;

    static void activate(
        GtkApplication*,
        gpointer);

public:

    Application();

    int run(
        int argc,
        char** argv);
};
}
