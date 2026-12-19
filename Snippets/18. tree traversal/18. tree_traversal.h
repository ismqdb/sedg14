/* ******************************************************************************** */

#pragma once

/* ******************************************************************************** */

#include <stdio.h>

/* ******************************************************************************** */

#include "../00. includes/tree node/tree_node.h"
#include "../00. includes/parse tree/parse_tree.h"

/* ******************************************************************************** */

#include "../12. stack/12. stack_array.h"
#include "../13. queue/13. queue_array.h"

/* ******************************************************************************** */

void levelOrder(struct treeNode*);
void preOrder(struct treeNode*);
void inOrder(struct treeNode*);
void postOrder(struct treeNode*);

/* ******************************************************************************** */

void preOrderIterative(struct treeNode*);

/* ******************************************************************************** */

void preOrderRecursive(struct treeNode*);
void inOrderRecursive(struct treeNode*);

/* ******************************************************************************** */