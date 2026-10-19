#include "ui/main_window.h"

#include "ui/environment/environment_view.h"
#include "ui/driver/driver_view.h"
#include "ui/printer/printer_view.h"
#include "ui/monitor/monitor_view.h"
#include "ui/log/log_view.h"


namespace lpm::ui {


MainWindow::MainWindow(
    GtkApplication* application,
    lpm::ApplicationCore& core)
    :
    core_(core)
{
    /*
     * Create main window
     */
    window_ =
        gtk_application_window_new(application);


    gtk_window_set_title(
        GTK_WINDOW(window_),
        "Linux Printer Manager");


    /*
     * Initial window size
     *
     * User can resize the window freely.
     */
    gtk_window_set_default_size(
        GTK_WINDOW(window_),
        1000,
        700);


    /*
     * Minimum window size
     */
    gtk_window_set_resizable(
        GTK_WINDOW(window_),
        TRUE);


    /*
     * Main container
     */
    GtkWidget* main_box =
        gtk_box_new(
            GTK_ORIENTATION_VERTICAL,
            0);


    gtk_window_set_child(
        GTK_WINDOW(window_),
        main_box);


    /*
     * Navigation
     */
    GtkWidget* navigation =
        gtk_stack_switcher_new();


    gtk_box_append(
        GTK_BOX(main_box),
        navigation);


    /*
     * Stack
     */
    stack_ =
        gtk_stack_new();


    gtk_stack_set_transition_type(
        GTK_STACK(stack_),
        GTK_STACK_TRANSITION_TYPE_SLIDE_UP_DOWN);//GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT


    //gtk_widget_set_vexpand(
    gtk_widget_set_hexpand(
        stack_,
        TRUE);


    gtk_widget_set_hexpand(
        stack_,
        TRUE);


    /*
     * Connect navigation to stack
     */
    gtk_stack_switcher_set_stack(
        GTK_STACK_SWITCHER(navigation),
        GTK_STACK(stack_));


    /*
     * Scroll container
     */
    scrolled_window_ =
        gtk_scrolled_window_new();


    gtk_scrolled_window_set_policy(
        GTK_SCROLLED_WINDOW(scrolled_window_),
        GTK_POLICY_AUTOMATIC,
        GTK_POLICY_AUTOMATIC);


    gtk_widget_set_vexpand(
        scrolled_window_,
        TRUE);


    gtk_widget_set_hexpand(
        scrolled_window_,
        TRUE);


    /*
     * Put Stack inside ScrolledWindow
     */
    gtk_scrolled_window_set_child(
        GTK_SCROLLED_WINDOW(scrolled_window_),
        stack_);


    gtk_box_append(
        GTK_BOX(main_box),
        scrolled_window_);


    /*
     * Environment
     */
    auto* environment_view =
        new EnvironmentView(
            core_.environment_manager());


    gtk_stack_add_titled(
        GTK_STACK(stack_),
        environment_view->widget(),
        "environment",
        "Environment");


    /*
     * Driver
     */
    auto* driver_view =
        new DriverView(
            core_.driver_manager());


    gtk_stack_add_titled(
        GTK_STACK(stack_),
        driver_view->widget(),
        "driver",
        "Driver");


    /*
     * Printer
     */
    auto* printer_view =
        new PrinterView(
            core_.printer_manager());


    gtk_stack_add_titled(
        GTK_STACK(stack_),
        printer_view->widget(),
        "printer",
        "Printer");


    /*
     * Monitor
     */
    auto* monitor_view =
        new MonitorView();


    gtk_stack_add_titled(
        GTK_STACK(stack_),
        monitor_view->widget(),
        "monitor",
        "Monitor");


    /*
     * Log
     */
    auto* log_view =
        new LogView();


    gtk_stack_add_titled(
        GTK_STACK(stack_),
        log_view->widget(),
        "log",
        "Log");


    /*
     * Show window
     */
    gtk_window_present(
        GTK_WINDOW(window_));
}


GtkWidget*
MainWindow::widget()
{
    return window_;
}


} // namespace lpm::ui
