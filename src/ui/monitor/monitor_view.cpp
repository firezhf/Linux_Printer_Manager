#include "ui/monitor/monitor_view.h"
namespace lpm::ui { GtkWidget* MonitorView::widget() { if(!w_) w_=gtk_label_new("Status Monitor"); return w_; } }
