/* ******************************************************************************** */

#ifndef HEADER_18_TREE_TRAVERSAL_H
#define HEADER_18_TREE_TRAVERSAL_H

/* ******************************************************************************** */

#include <stdio.h>

/* ******************************************************************************** */

#include "../00. includes/tree node/tree_node.h"
#include "../00. includes/parse tree/parse_tree.h"

/* ******************************************************************************** */

#include "../12. stack/12. stack_array.h"
#include "../13. queue/13. queue_array.h"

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

#endif /* HEADER_18_TREE_TRAVERSAL_H */

/* ******************************************************************************** */