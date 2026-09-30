#pragma once
#include <gtk/gtk.h>
namespace lpm::ui { class LogView { GtkWidget* w_{nullptr}; public: GtkWidget* widget(); }; }
