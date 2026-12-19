/* ******************************************************************************** */

#pragma once

/* ******************************************************************************** */

#include <stdlib.h>

/* ******************************************************************************** */

#include "../00. includes/treeNodeDataType.h"
#include "../00. includes/tree node/treeNode.h"

/* ******************************************************************************** */

struct queueArray {
    enum treeNodeType type;
    union {
        int* integer;
        struct treeNode **treeNode;
    } data;
    int head;
    int tail;
    int chunk_size;
    int current_size;
};

/* ******************************************************************************** */

void queueArrayPutInt(struct queueArray*, int);

/* ******************************************************************************** */

void queueArrayPutTreeNode(struct queueArray*, struct treeNode*);

/* ******************************************************************************** */

int queueArrayGetInt(struct queueArray*);

/* ******************************************************************************** */

struct treeNode* queueArrayGetTreeNode(struct queueArray*);

/* ******************************************************************************** */

struct queueArray queueArrayInit(enum treeNodeType, int);

/* ******************************************************************************** */

void queueArrayDeinit(struct queueArray*);

/* ******************************************************************************** */

int queueArrayIsEmpty(struct queueArray*);

/* ******************************************************************************** */