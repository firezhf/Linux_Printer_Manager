#include "ui/driver/driver_view.h"



namespace lpm::ui {



DriverView::DriverView(
    DriverManager& manager)
    :
    manager_(manager)
{


root_ =
gtk_box_new(
GTK_ORIENTATION_VERTICAL,
5);



auto drivers =
manager_.list_drivers();



std::string text =
"Installed Printer Drivers\n\n";



for(auto &d:drivers)
{

text +=
d.package
+
"\n";

}



auto label =
gtk_label_new(
text.c_str());


gtk_box_append(
GTK_BOX(root_),
label);


}



GtkWidget*
DriverView::widget()
{

return root_;

}


}