#pragma once
#include <gtk/gtk.h>
namespace lpm::ui { class BaseView { public: virtual ~BaseView()=default; virtual GtkWidget* widget()=0; }; }
