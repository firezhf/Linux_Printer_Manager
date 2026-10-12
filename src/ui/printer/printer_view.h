#pragma once

#include <gtk/gtk.h>

#include <string>

#include "application/printer/printer_manager.h"

namespace lpm::ui {

class PrinterView {
public:
    explicit PrinterView(lpm::PrinterManager& manager);

    GtkWidget* widget();
    void refresh();

private:
    lpm::PrinterManager& manager_;

    GtkWidget* root_ = nullptr;
    GtkWidget* printer_list_ = nullptr;
    GtkWidget* details_box_ = nullptr;

    GtkWidget* name_label_ = nullptr;
    GtkWidget* state_label_ = nullptr;

    GtkWidget* add_button_ = nullptr;
    GtkWidget* delete_button_ = nullptr;
    GtkWidget* properties_button_ = nullptr;

    std::string selected_printer_;

    void create_ui();
    void update_details(const std::string& name);
    void update_action_buttons();

    static void on_printer_selected(
        GtkListBox* list,
        GtkListBoxRow* row,
        gpointer user_data);

    static void on_add_clicked(
        GtkButton* button,
        gpointer user_data);

    static void on_delete_clicked(
        GtkButton* button,
        gpointer user_data);

    static void on_properties_clicked(
        GtkButton* button,
        gpointer user_data);
};

} // namespace lpm::ui