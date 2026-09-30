#pragma once

#include <gtk/gtk.h>

#include "application/environment/environment_manager.h"


namespace lpm::ui {


class EnvironmentView
{

private:

    GtkWidget* root_;

    lpm::EnvironmentManager& manager_;


public:


    EnvironmentView(
        lpm::EnvironmentManager& manager);



    GtkWidget* widget();


};


}