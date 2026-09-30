#include "ui/main_window.h"
#include "ui/environment/environment_view.h"
#include "ui/driver/driver_view.h"
#include "ui/printer/printer_view.h"
#include "ui/monitor/monitor_view.h"
#include "ui/log/log_view.h"
namespace lpm::ui
{
    MainWindow::MainWindow(GtkApplication* app, ApplicationCore& core):core_(core)
    {
        window_=gtk_application_window_new(app);
        gtk_window_set_title(GTK_WINDOW(window_),"Linux Printer Manager");
        gtk_window_set_default_size(GTK_WINDOW(window_),1000,700);
        auto* box=gtk_box_new(GTK_ORIENTATION_VERTICAL,0);
        auto* header=gtk_header_bar_new(); gtk_box_append(GTK_BOX(box),header);
        auto* stack=gtk_stack_new();
        auto* sw=gtk_stack_switcher_new(); gtk_stack_switcher_set_stack(GTK_STACK_SWITCHER(sw),GTK_STACK(stack));
        gtk_header_bar_set_title_widget(GTK_HEADER_BAR(header),sw);
        
        EnvironmentView a(
            core_.environment_manager());

        DriverView b(
            core_.driver_manager());
        PrinterView c(core_.printer_manager());
        MonitorView d;
        LogView e;
        gtk_stack_add_titled(GTK_STACK(stack),a.widget(),"environment","Environment");
        gtk_stack_add_titled(GTK_STACK(stack),b.widget(),"driver","Driver");
        gtk_stack_add_titled(GTK_STACK(stack),c.widget(),"printer","Printer");
        gtk_stack_add_titled(GTK_STACK(stack),d.widget(),"monitor","Monitor");
        gtk_stack_add_titled(GTK_STACK(stack),e.widget(),"log","Log");
        gtk_box_append(GTK_BOX(box),stack); gtk_window_set_child(GTK_WINDOW(window_),box);
    }
}
