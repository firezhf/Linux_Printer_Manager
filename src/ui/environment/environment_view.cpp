#include "ui/environment/environment_view.h"



namespace lpm::ui {



EnvironmentView::EnvironmentView(
    lpm::EnvironmentManager& manager)
    :
    manager_(manager)
{


    root_ =
        gtk_box_new(
            GTK_ORIENTATION_VERTICAL,
            5);



    auto info =
        manager_.get_environment();



    std::string text;


    text =
        "Distribution: "
        +
        info.distribution
        +
        "\n\nKernel: "
        +
        info.kernel
        +
        "\n\nArchitecture: "
        +
        info.architecture
        +
        "\n\nGTK Version: "
        +
        info.gtk_version
        +
        "\n\nCUPS Version: "
        +
        info.cups_version;



    auto label =
        gtk_label_new(
            text.c_str());



    gtk_box_append(
        GTK_BOX(root_),
        label);


}



GtkWidget*
EnvironmentView::widget()
{
    return root_;
}



}