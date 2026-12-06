#ifndef UGTKNODE_ITEM_H
#define UGTKNODE_ITEM_H

#include <glib-object.h>

typedef struct UgetNode UgetNode;

G_BEGIN_DECLS

#define UGTKNODE_TYPE_ITEM (ugtknode_item_get_type())
G_DECLARE_FINAL_TYPE(UgtkNodeItem, ugtknode_item, UGTKNODE, ITEM, GObject)

UgtkNodeItem *ugtknode_item_new(UgetNode *node);
UgetNode *ugtknode_item_get_node(UgtkNodeItem *self);

G_END_DECLS

#endif
