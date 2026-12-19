/* ******************************************************************************** */

#include "./13. queueArray.h"

/* ******************************************************************************** */

void queueArrayPutInt(struct queueArray *queue, int v){
    if(queue->tail == queue->current_size){
        queue->current_size += queue->chunk_size;
        queue->data.integer = (int*)realloc(queue->data.integer, queue->current_size*sizeof(int));
    }
    queue->data.integer[queue->tail++] = v;
}

/* ******************************************************************************** */

void queueArrayPutTreeNode(struct queueArray *queue, struct treeNode *v){
    if(queue->tail == queue->current_size){
        queue->current_size += queue->chunk_size;
        queue->data.treeNode = 
            (struct treeNode**)realloc(
                queue->data.treeNode, 
                queue->current_size*sizeof(struct treeNode)
            );
    }
    queue->data.treeNode[queue->tail++] = v;
}

/* ******************************************************************************** */

int queueArrayGetInt(struct queueArray *queue){
    int t = queue->data.integer[queue->head++];
    if(queue->head == queue->tail){
        queue->head = 0;
        queue->tail = 0;
    }
    return t;
}

/* ******************************************************************************** */

struct treeNode* queueArrayGetTreeNode(struct queueArray *queue){
    struct treeNode *t = queue->data.treeNode[queue->head++];
    if(queue->head == queue->tail){
        queue->head = 0;
        queue->tail = 0;
    }
    return t;
}

/* ******************************************************************************** */

struct queueArray queueArrayInit(enum treeNodeType type, int size){
    struct queueArray queue;
    queue.chunk_size = 25;
    queue.current_size = 0;
    queue.type = type;

    queue.current_size = size;

    switch(type){
        case STACK_TYPE_TREE:
            queue.data.integer = (int*)malloc(queue.current_size*sizeof(int));
        break;

        case TREE_NODE_TYPE_TREE:
            queue.data.treeNode = (struct treeNode**)malloc(
                queue.current_size*sizeof(struct treeNode)
            );
        break;
    }

    queue.head = 0;
    queue.tail = 0;
    return queue;
}

/* ******************************************************************************** */

int queueArrayIsEmpty(struct queueArray *queue){
    return queue->head == queue->tail;
}

/* ******************************************************************************** */

void queueArrayDeinit(struct queueArray *queue){
    queue->head = 0;
    queue->tail = 0;

    switch(queue->type){
        case STACK_TYPE_TREE:
            free(queue->data.integer);
        break;

        case TREE_NODE_TYPE_TREE:
            free(queue->data.treeNode);
        break;
    }
}

/* ******************************************************************************** */