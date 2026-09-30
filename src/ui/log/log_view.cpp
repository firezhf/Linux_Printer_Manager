#include "ui/log/log_view.h"
namespace lpm::ui { GtkWidget* LogView::widget() { if(!w_) w_=gtk_label_new("Logs"); return w_; } }
