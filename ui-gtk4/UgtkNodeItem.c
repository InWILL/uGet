#include "UgtkApp.h"
#include "UgtkNodeItem.h"

struct _UgtkNodeItem {
    GObject parent_instance;
    UgetNode *node; /* Borrowed; the node owner must outlive this item. */
    char *name;
    guint64 complete;
    guint64 size;
    int percent;
    gint64 elapsed;
    gint64 added_on;
};

G_DEFINE_TYPE(UgtkNodeItem, ugtknode_item, G_TYPE_OBJECT)

enum {
    PROP_0,
    PROP_NAME,
    PROP_COMPLETE,
    PROP_SIZE,
    PROP_PERCENT,
    PROP_ELAPSED,
    PROP_ADDED_ON,
    N_PROPERTIES
};

static GParamSpec *properties[N_PROPERTIES];

static void ugtknode_item_get_property(GObject *object,
                                       guint property_id,
                                       GValue *value,
                                       GParamSpec *pspec)
{
    UgtkNodeItem *self = UGTKNODE_ITEM(object);

    switch (property_id) {
    case PROP_NAME:
        g_value_set_string(value, self->name);
        break;
    case PROP_COMPLETE:
        g_value_set_uint64(value, self->complete);
        break;
    case PROP_SIZE:
        g_value_set_uint64(value, self->size);
        break;
    case PROP_PERCENT:
        g_value_set_int(value, self->percent);
        break;
    case PROP_ELAPSED:
        g_value_set_int64(value, self->elapsed);
        break;
    case PROP_ADDED_ON:
        g_value_set_int64(value, self->added_on);
        break;
    default:
        G_OBJECT_WARN_INVALID_PROPERTY_ID(object, property_id, pspec);
    }
}

static void ugtknode_item_set_property(GObject *object,
                                       guint property_id,
                                       const GValue *value,
                                       GParamSpec *pspec)
{
    UgtkNodeItem *self = UGTKNODE_ITEM(object);

    switch (property_id) {
    case PROP_NAME:
        g_free(self->name);
        self->name = g_value_dup_string(value);
        break;
    case PROP_COMPLETE:
        self->complete = g_value_get_uint64(value);
        break;
    case PROP_SIZE:
        self->size = g_value_get_uint64(value);
        break;
    case PROP_PERCENT:
        self->percent = g_value_get_int(value);
        break;
    case PROP_ELAPSED:
        self->elapsed = g_value_get_int64(value);
        break;
    case PROP_ADDED_ON:
        self->added_on = g_value_get_int64(value);
        break;
    default:
        G_OBJECT_WARN_INVALID_PROPERTY_ID(object, property_id, pspec);
    }
}

static void ugtknode_item_finalize(GObject *object)
{
    UgtkNodeItem *self = UGTKNODE_ITEM(object);
    g_clear_pointer(&self->name, g_free);
    G_OBJECT_CLASS(ugtknode_item_parent_class)->finalize(object);
}

static void ugtknode_item_class_init(UgtkNodeItemClass *klass)
{
    GObjectClass *object_class = G_OBJECT_CLASS(klass);

    object_class->get_property = ugtknode_item_get_property;
    object_class->set_property = ugtknode_item_set_property;
    object_class->finalize = ugtknode_item_finalize;

    properties[PROP_NAME] =
        g_param_spec_string("name", "Name", "Download name", NULL,
                            G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS);
    properties[PROP_COMPLETE] =
        g_param_spec_uint64("complete", "Complete", "Downloaded bytes",
                            0, G_MAXUINT64, 0,
                            G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS);
    properties[PROP_SIZE] =
        g_param_spec_uint64("size", "Size", "Total download size in bytes",
                            0, G_MAXUINT64, 0,
                            G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS);
    properties[PROP_PERCENT] =
        g_param_spec_int("percent", "Percent", "Download completion percentage",
                         0, 100, 0,
                         G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS);
    properties[PROP_ELAPSED] =
        g_param_spec_int64("elapsed", "Elapsed", "Elapsed download time in seconds",
                           0, G_MAXINT64, 0,
                           G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS);
    properties[PROP_ADDED_ON] =
        g_param_spec_int64("added-on", "Added on",
                           "Unix timestamp when the download was added",
                           0, G_MAXINT64, 0,
                           G_PARAM_READWRITE | G_PARAM_STATIC_STRINGS);

    g_object_class_install_properties(object_class, N_PROPERTIES, properties);
}

static void ugtknode_item_init(UgtkNodeItem *self)
{
}

UgtkNodeItem *ugtknode_item_new(UgetNode *node)
{
    UgtkNodeItem *self = g_object_new(UGTKNODE_TYPE_ITEM, NULL);
    self->node = node;
    return self;
}

UgetNode *ugtknode_item_get_node(UgtkNodeItem *self)
{
    g_return_val_if_fail(UGTKNODE_IS_ITEM(self), NULL);
    return self->node;
}

G_MODULE_EXPORT void on_name_setup(GtkSignalListItemFactory *factory, GtkListItem *list_item, gpointer user_data) {
    GtkWidget *label = gtk_label_new(NULL);
    gtk_label_set_xalign(GTK_LABEL(label), 0.0);
    gtk_list_item_set_child(list_item, label);
}

G_MODULE_EXPORT void on_value_setup(GtkSignalListItemFactory *factory, GtkListItem *list_item, gpointer user_data) {
    GtkWidget *label = gtk_label_new(NULL);
    gtk_label_set_xalign(GTK_LABEL(label), 1.0);
    gtk_list_item_set_child(list_item, label);
}

G_MODULE_EXPORT void on_name_bind(GtkSignalListItemFactory *factory, GtkListItem *list_item, gpointer user_data) {
    GtkWidget *label = gtk_list_item_get_child(list_item);
    UgtkNodeItem *item = gtk_list_item_get_item(list_item);
    char *name = NULL;
    g_object_get(item, "name", &name, NULL);
    gtk_label_set_text(GTK_LABEL(label), name != NULL ? name : "");
    g_free(name);
}

G_MODULE_EXPORT void on_complete_bind(GtkSignalListItemFactory *factory, GtkListItem *list_item, gpointer user_data) {
    GtkWidget *label = gtk_list_item_get_child(list_item);
    UgtkNodeItem *item = gtk_list_item_get_item(list_item);
    guint64 complete;
    g_object_get(item, "complete", &complete, NULL);
    char *text = g_format_size_full(complete, G_FORMAT_SIZE_IEC_UNITS);
    gtk_label_set_text(GTK_LABEL(label), text);
    g_free(text);
}

G_MODULE_EXPORT void on_size_bind(GtkSignalListItemFactory *factory, GtkListItem *list_item, gpointer user_data) {
    GtkWidget *label = gtk_list_item_get_child(list_item);
    UgtkNodeItem *item = gtk_list_item_get_item(list_item);
    guint64 size;
    g_object_get(item, "size", &size, NULL);
    char *text = g_format_size_full(size, G_FORMAT_SIZE_IEC_UNITS);
    gtk_label_set_text(GTK_LABEL(label), text);
    g_free(text);
}

G_MODULE_EXPORT void on_percent_setup(GtkSignalListItemFactory *factory, GtkListItem *list_item, gpointer user_data) {
    GtkWidget *progressbar = gtk_progress_bar_new();
    gtk_list_item_set_child(list_item, progressbar);
}

G_MODULE_EXPORT void on_percent_bind(GtkSignalListItemFactory *factory, GtkListItem *list_item, gpointer user_data) {
    GtkWidget *progressbar = gtk_list_item_get_child(list_item);
    UgtkNodeItem *item = gtk_list_item_get_item(list_item);
    int percent;
    g_object_get(item, "percent", &percent, NULL);
    gtk_progress_bar_set_fraction(GTK_PROGRESS_BAR(progressbar), percent / 100.0);
    gtk_progress_bar_set_show_text(GTK_PROGRESS_BAR(progressbar), TRUE);
    gtk_progress_bar_set_text(GTK_PROGRESS_BAR(progressbar), g_strdup_printf("%d%%", percent));
}

G_MODULE_EXPORT void on_elapsed_bind(GtkSignalListItemFactory *factory, GtkListItem *list_item, gpointer user_data) {
    GtkWidget *label = gtk_list_item_get_child(list_item);
    UgtkNodeItem *item = gtk_list_item_get_item(list_item);
    gint64 elapsed;
    g_object_get(item, "elapsed", &elapsed, NULL);

    gint64 hours = elapsed / 3600;
    gint64 minutes = (elapsed % 3600) / 60;
    gint64 seconds = elapsed % 60;
    char *text = hours > 0
        ? g_strdup_printf("%" G_GINT64_FORMAT ":%02" G_GINT64_FORMAT ":%02" G_GINT64_FORMAT,
                          hours, minutes, seconds)
        : g_strdup_printf("%" G_GINT64_FORMAT ":%02" G_GINT64_FORMAT,
                          minutes, seconds);
    gtk_label_set_text(GTK_LABEL(label), text);
    g_free(text);
}

G_MODULE_EXPORT void on_added_on_bind(GtkSignalListItemFactory *factory, GtkListItem *list_item, gpointer user_data) {
    GtkWidget *label = gtk_list_item_get_child(list_item);
    UgtkNodeItem *item = gtk_list_item_get_item(list_item);
    gint64 added_on;
    g_object_get(item, "added-on", &added_on, NULL);

    GDateTime *date_time = added_on > 0 ? g_date_time_new_from_unix_local(added_on) : NULL;
    char *text = date_time != NULL ? g_date_time_format(date_time, "%Y-%m-%d %H:%M") : g_strdup("");
    gtk_label_set_text(GTK_LABEL(label), text);
    g_free(text);
    g_clear_pointer(&date_time, g_date_time_unref);
}