#include <gtk/gtk.h>
#include <libxfce4panel/libxfce4panel.h>

typedef enum { BACK, PLAY_PAUSE, NEXT } Action;

typedef struct MprisPlugin MprisPlugin;

typedef struct  {
    MprisPlugin *plugin;
    GtkWidget *btn;
    Action action;
} Button;

struct MprisPlugin  {
    XfcePanelPlugin *plugin;
    GtkWidget *box;
    Button buttons[3];
};

static void
create_button (Button *button, MprisPlugin *plugin, Action action, const gchar *icon_name){
    button->plugin = plugin;
    button->action = action;
    button->btn = xfce_panel_create_button ();
    GtkWidget *icon = gtk_image_new_from_icon_name (icon_name, GTK_ICON_SIZE_BUTTON);
    gtk_container_add (GTK_CONTAINER (button->btn), icon);
}

static void
on_clicked (GtkButton *widget, gpointer user_data)
{
    g_message ("pulsado");
}

static void
construct (XfcePanelPlugin *plugin)
{
    MprisPlugin *data = g_new0(MprisPlugin, 1);
    data->plugin = plugin;
    data->box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 0);
    create_button(&data->buttons[0], data, BACK, "media-skip-backward-symbolic");
    g_signal_connect (data->buttons[0].btn, "clicked", G_CALLBACK (on_clicked), NULL);
    gtk_box_pack_start (GTK_BOX (data->box), data->buttons[0].btn, FALSE, FALSE, 0);

    create_button(&data->buttons[1], data, PLAY_PAUSE, "media-playback-start-symbolic");
    g_signal_connect (data->buttons[1].btn, "clicked", G_CALLBACK (on_clicked), NULL);
    gtk_box_pack_start (GTK_BOX (data->box), data->buttons[1].btn, FALSE, FALSE, 0);

    create_button(&data->buttons[2], data, NEXT, "media-skip-forward-symbolic");
    g_signal_connect (data->buttons[2].btn, "clicked", G_CALLBACK (on_clicked), NULL);
    gtk_box_pack_start (GTK_BOX (data->box), data->buttons[2].btn, FALSE, FALSE, 0);

    gtk_container_add (GTK_CONTAINER (plugin), data->box);
    gtk_widget_show_all (GTK_WIDGET (plugin));
}

XFCE_PANEL_PLUGIN_REGISTER (construct)