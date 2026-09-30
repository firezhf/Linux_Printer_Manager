#include "ui/printer/printer_view.h"


namespace lpm::ui {


PrinterView::PrinterView(
    lpm::PrinterManager& manager)
    :
    manager_(manager)
{

    root_ =
        gtk_box_new(
            GTK_ORIENTATION_VERTICAL,
            5);


    list_ =
        gtk_list_box_new();


    gtk_box_append(
        GTK_BOX(root_),
        list_);


    refresh();

}



void PrinterView::refresh()
{


    auto printers =
        manager_.list_printers();



    for(auto &printer : printers)
    {


        std::string text;


        text =
            printer.name
            +
            "   "
            +
            printer.state;



        GtkWidget* row =
            gtk_label_new(
                text.c_str());


        gtk_list_box_append(
            GTK_LIST_BOX(list_),
            row);

    }


}



GtkWidget*
PrinterView::widget()
{
    return root_;
}


}