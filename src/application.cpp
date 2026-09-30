#include "application.h"
#include "ui/main_window.h"
#include "common/logger.h"
#include "infrastructure/cups/cups_client.h"
#include <iostream>
namespace lpm {
Application::Application()
{
    cups_ = std::make_unique<CupsClient>();

    auto printers = cups_->get_printers();

    for (auto &p : printers)
    {
        std::cout
            << "Printer: "
            << p.name
            << std::endl;

        std::cout
            << "URI: "
            << p.device_uri
            << std::endl;

        std::cout
            << "Model: "
            << p.make_model
            << std::endl;

        std::cout
            << "Default: "
            << p.is_default
            << std::endl;
    }


    core_ =
        std::make_unique<ApplicationCore>(*cups_);
}

void Application::activate(
    GtkApplication* app,
    gpointer data)
{
    auto* self =
        static_cast<Application*>(data);


    auto* win =
        new ui::MainWindow(
            app,
            *self->core_);


    gtk_window_present(
        GTK_WINDOW(win->widget()));
}



int Application::run(
    int argc,
    char** argv)
{

    Logger::init();


    auto* app =
        gtk_application_new(
            "com.example.LinuxPrinterManager",
            G_APPLICATION_DEFAULT_FLAGS);


    g_signal_connect(
        app,
        "activate",
        G_CALLBACK(Application::activate),
        this);



    int result =
        g_application_run(
            G_APPLICATION(app),
            argc,
            argv);



    g_object_unref(app);


    return result;
}
}
