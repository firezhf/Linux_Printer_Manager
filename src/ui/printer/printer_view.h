#pragma once

#include <gtk/gtk.h>

#include "application/printer/printer_manager.h"


namespace lpm::ui {


class PrinterView
{

private:

    GtkWidget* root_;

    GtkWidget* list_;


    lpm::PrinterManager& manager_;


public:


    PrinterView(
        lpm::PrinterManager& manager);


    GtkWidget* widget();


    void refresh();

};


}