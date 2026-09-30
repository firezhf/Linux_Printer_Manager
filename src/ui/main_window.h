#pragma once
#include <gtk/gtk.h>
#include "application/application_core.h"
namespace lpm::ui {
class MainWindow {
 GtkWidget* window_{nullptr};
 ApplicationCore& core_;
public:
 MainWindow(GtkApplication*, ApplicationCore&);
 GtkWidget* widget() const {return window_;}
};
}
