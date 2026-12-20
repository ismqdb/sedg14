/* ******************************************************************************** */

#ifndef TREE_TRAVERSAL_H
#define TREE_TRAVERSAL_H

/* ******************************************************************************** */

#include <stdio.h>

/* ******************************************************************************** */

#include "../00. includes/tree node/tree_node.h"
#include "../00. includes/parse tree/parse_tree.h"

/* ******************************************************************************** */

#include "../12. stack/stack_array.h"
#include "../13. queue/queue_array.h"

/* ******************************************************************************** */

void level_order(struct tree_node*);
void pre_order(struct tree_node*);
void in_order(struct tree_node*);
void post_order(struct tree_node*);

/* ******************************************************************************** */

void pre_order_iterative(struct tree_node*);

/* ******************************************************************************** */

void pre_order_recursive(struct tree_node*);
void in_order_recursive(struct tree_node*);

/* ******************************************************************************** */

#endif /* TREE_TRAVERSAL_H */

/* ******************************************************************************** */