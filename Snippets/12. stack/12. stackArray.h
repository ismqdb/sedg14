/* ******************************************************************************** */

#pragma once

/* ******************************************************************************** */

#include "./12. stackType.h"

/* ******************************************************************************** */

#include <stdlib.h>

#ifdef __linux__
    #include <pthread.h>
#endif

/* ******************************************************************************** */

#include "../00. includes/treeNodeDataType.h"
#include "../00. includes/tree node/treeNode.h"

#include "../00. includes/macros.h"

/* ******************************************************************************** */

struct stackArray {
    enum stackType type;

    union {
        int* integer;
        struct treeNode** treeNode;
    } data;

    int p;
    int currentSize;
    int chunkSize;

    #ifdef __linux__
        pthread_mutex_t dataMutex;
        pthread_mutex_t ptrMutex;
        pthread_cond_t hasDataCondVar;
    #endif
};

/* ******************************************************************************** */

void stackArrayPushInt(struct stackArray*, int);
void stackArrayPushTreeNode(struct stackArray*, struct treeNode*);

/* ******************************************************************************** */

int stackArrayPopInt(struct stackArray*);
struct treeNode* stackArrayPopTreeNode(struct stackArray*);

/* ******************************************************************************** */

struct stackArray stackArrayInit(enum stackType, int);

/* ******************************************************************************** */

void stackArrayDeinit(struct stackArray*);

/* ******************************************************************************** */

int stackArrayIsEmpty(struct stackArray*);

/* ******************************************************************************** */

int stackArraySize(struct stackArray*);

/* ******************************************************************************** */