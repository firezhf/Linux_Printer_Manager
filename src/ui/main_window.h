#pragma once

#include <gtk/gtk.h>

#include "application/application_core.h"


namespace lpm::ui {

class MainWindow
{
private:
    GtkWidget* window_ = nullptr;
    GtkWidget* stack_ = nullptr;
    GtkWidget* scrolled_window_ = nullptr;

    lpm::ApplicationCore& core_;

public:
    MainWindow(
        GtkApplication* application,
        lpm::ApplicationCore& core);

    GtkWidget* widget();

};

}