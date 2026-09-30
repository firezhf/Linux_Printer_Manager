#pragma once

#include <gtk/gtk.h>

#include "application/driver/driver_manager.h"


namespace lpm::ui {


class DriverView
{

GtkWidget* root_;

DriverManager& manager_;


public:

DriverView(
    DriverManager& manager);


GtkWidget* widget();


};


}