#include "ui/printer/printer_view.h"

#include <string>

namespace lpm::ui {

PrinterView::PrinterView(lpm::PrinterManager& manager)
    : manager_(manager)
{
    create_ui();
    refresh();
}

GtkWidget* PrinterView::widget()
{
    return root_;
}

void PrinterView::create_ui()
{
    // Main container
    root_ = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);

    gtk_widget_set_hexpand(root_, TRUE);
    gtk_widget_set_vexpand(root_, TRUE);

    gtk_widget_set_margin_top(root_, 12);
    gtk_widget_set_margin_bottom(root_, 12);
    gtk_widget_set_margin_start(root_, 12);
    gtk_widget_set_margin_end(root_, 12);

    // Toolbar
    GtkWidget* toolbar =
        gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);

    GtkWidget* title =
        gtk_label_new("Printer Management");

    gtk_label_set_xalign(GTK_LABEL(title), 0.0);
    gtk_widget_set_hexpand(title, TRUE);

    add_button_ = gtk_button_new_with_label("Add");
    delete_button_ = gtk_button_new_with_label("Delete");
    properties_button_ =
        gtk_button_new_with_label("Properties");

    gtk_box_append(GTK_BOX(toolbar), title);
    gtk_box_append(GTK_BOX(toolbar), add_button_);
    gtk_box_append(GTK_BOX(toolbar), delete_button_);
    gtk_box_append(GTK_BOX(toolbar), properties_button_);

    gtk_box_append(GTK_BOX(root_), toolbar);

    // Left and right panes
    GtkWidget* paned =
        gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);

    gtk_widget_set_hexpand(paned, TRUE);
    gtk_widget_set_vexpand(paned, TRUE);

    gtk_paned_set_position(GTK_PANED(paned), 280);
    gtk_paned_set_shrink_start_child(GTK_PANED(paned), FALSE);
    gtk_paned_set_shrink_end_child(GTK_PANED(paned), FALSE);

    // Left: printer list
    GtkWidget* list_scroll =
        gtk_scrolled_window_new();

    printer_list_ = gtk_list_box_new();

    gtk_list_box_set_selection_mode(
        GTK_LIST_BOX(printer_list_),
        GTK_SELECTION_SINGLE);

    gtk_scrolled_window_set_policy(
        GTK_SCROLLED_WINDOW(list_scroll),
        GTK_POLICY_AUTOMATIC,
        GTK_POLICY_AUTOMATIC);

    gtk_scrolled_window_set_child(
        GTK_SCROLLED_WINDOW(list_scroll),
        printer_list_);

    gtk_widget_set_size_request(list_scroll, 200, -1);

    gtk_paned_set_start_child(
        GTK_PANED(paned), list_scroll);

    // Right: printer details
    GtkWidget* details_scroll =
        gtk_scrolled_window_new();

    details_box_ =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);

    gtk_widget_set_margin_top(details_box_, 16);
    gtk_widget_set_margin_bottom(details_box_, 16);
    gtk_widget_set_margin_start(details_box_, 16);
    gtk_widget_set_margin_end(details_box_, 16);

    GtkWidget* details_title =
        gtk_label_new("Printer Details");

    gtk_label_set_xalign(
        GTK_LABEL(details_title), 0.0);

    gtk_box_append(
        GTK_BOX(details_box_), details_title);

    name_label_ = gtk_label_new("Printer: Not selected");
    state_label_ = gtk_label_new("Status: -");

    gtk_label_set_xalign(GTK_LABEL(name_label_), 0.0);
    gtk_label_set_xalign(GTK_LABEL(state_label_), 0.0);

    gtk_label_set_selectable(GTK_LABEL(name_label_), TRUE);
    gtk_label_set_selectable(GTK_LABEL(state_label_), TRUE);

    gtk_box_append(GTK_BOX(details_box_), name_label_);
    gtk_box_append(GTK_BOX(details_box_), state_label_);

    gtk_scrolled_window_set_policy(
        GTK_SCROLLED_WINDOW(details_scroll),
        GTK_POLICY_AUTOMATIC,
        GTK_POLICY_AUTOMATIC);

    gtk_scrolled_window_set_child(
        GTK_SCROLLED_WINDOW(details_scroll),
        details_box_);

    gtk_widget_set_hexpand(details_scroll, TRUE);

    gtk_paned_set_end_child(
        GTK_PANED(paned), details_scroll);

    gtk_box_append(GTK_BOX(root_), paned);

    // Signals
    g_signal_connect(
        printer_list_,
        "row-selected",
        G_CALLBACK(on_printer_selected),
        this);

    g_signal_connect(
        add_button_,
        "clicked",
        G_CALLBACK(on_add_clicked),
        this);

    g_signal_connect(
        delete_button_,
        "clicked",
        G_CALLBACK(on_delete_clicked),
        this);

    g_signal_connect(
        properties_button_,
        "clicked",
        G_CALLBACK(on_properties_clicked),
        this);

    update_action_buttons();
}

void PrinterView::refresh()
{
    // Remove the previous list rows.
    while (GtkWidget* child =
               gtk_widget_get_first_child(printer_list_)) {
        gtk_list_box_remove(
            GTK_LIST_BOX(printer_list_), child);
    }

    selected_printer_.clear();

    // Clear details while refreshing.
    gtk_label_set_text(
        GTK_LABEL(name_label_), "Printer: Not selected");

    gtk_label_set_text(
        GTK_LABEL(state_label_), "Status: -");

    // Populate the list using PrinterManager.
    const auto printers = manager_.list_printers();

    for (const auto& printer : printers) {
        GtkWidget* row = gtk_list_box_row_new();

        GtkWidget* label = gtk_label_new(nullptr);

        const std::string text =
            printer.name + "\n" + printer.state;

        gtk_label_set_text(GTK_LABEL(label), text.c_str());
        gtk_label_set_xalign(GTK_LABEL(label), 0.0);

        gtk_widget_set_margin_top(label, 8);
        gtk_widget_set_margin_bottom(label, 8);
        gtk_widget_set_margin_start(label, 8);
        gtk_widget_set_margin_end(label, 8);

        gtk_list_box_row_set_child(
            GTK_LIST_BOX_ROW(row), label);

        // Store the printer name with the row.
        g_object_set_data_full(
            G_OBJECT(row),
            "printer-name",
            g_strdup(printer.name.c_str()),
            g_free);

        gtk_list_box_append(
            GTK_LIST_BOX(printer_list_), row);
    }

    update_action_buttons();
}

void PrinterView::update_details(const std::string& name)
{
    const auto printers = manager_.list_printers();

    for (const auto& printer : printers) {
        if (printer.name == name) {
            gtk_label_set_text(
                GTK_LABEL(name_label_),
                ("Printer: " + printer.name).c_str());

            gtk_label_set_text(
                GTK_LABEL(state_label_),
                ("Status: " + printer.state).c_str());

            return;
        }
    }

    gtk_label_set_text(
        GTK_LABEL(name_label_), "Printer: Not found");

    gtk_label_set_text(
        GTK_LABEL(state_label_), "Status: -");
}

void PrinterView::update_action_buttons()
{
    const bool selected = !selected_printer_.empty();

    gtk_widget_set_sensitive(delete_button_, selected);
    gtk_widget_set_sensitive(properties_button_, selected);

    // Add remains available even when no printer is selected.
    gtk_widget_set_sensitive(add_button_, TRUE);
}

void PrinterView::on_printer_selected(
    GtkListBox*,
    GtkListBoxRow* row,
    gpointer user_data)
{
    auto* self = static_cast<PrinterView*>(user_data);

    if (row == nullptr) {
        self->selected_printer_.clear();

        gtk_label_set_text(
            GTK_LABEL(self->name_label_),
            "Printer: Not selected");

        gtk_label_set_text(
            GTK_LABEL(self->state_label_),
            "Status: -");

        self->update_action_buttons();
        return;
    }

    const auto* name = static_cast<const char*>(
        g_object_get_data(G_OBJECT(row), "printer-name"));

    if (name == nullptr) {
        return;
    }

    self->selected_printer_ = name;
    self->update_details(self->selected_printer_);
    self->update_action_buttons();
}

void PrinterView::on_add_clicked(
    GtkButton*,
    gpointer user_data)
{
    auto* self = static_cast<PrinterView*>(user_data);

    // TODO: Open the Add Printer dialog.
    // Connect the dialog to the existing PrinterManager API.
    (void)self;
}

void PrinterView::on_delete_clicked(
    GtkButton*,
    gpointer user_data)
{
    auto* self = static_cast<PrinterView*>(user_data);

    // TODO: Confirm deletion, call PrinterManager,
    // and refresh the list after successful deletion.
    (void)self;
}

void PrinterView::on_properties_clicked(
    GtkButton*,
    gpointer user_data)
{
    auto* self = static_cast<PrinterView*>(user_data);

    // TODO: Open the selected printer's properties dialog.
    // Prepopulate it with the selected printer's current settings.
    (void)self;
}

} // namespace lpm::ui