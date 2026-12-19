/* ******************************************************************************** */

#include "./12. stackArray.h"

/* ******************************************************************************** */

struct stackArray stackArrayInit(enum stackType type, int size){
    struct stackArray stack;

    stack.currentSize = 0;
    stack.chunkSize = 25;
    stack.type = type;

    switch(type){
        case STACK_TYPE_INT:
            stack.data.integer = (int*)malloc(size * sizeof(int));
            break;
        case STACK_TYPE_TREE_NODE:
            stack.data.treeNode = 
                (struct treeNode**)malloc(size * sizeof(struct treeNode));
            break;
    }

    stack.p = 0;
    stack.currentSize += size;

    #ifdef __linux__
    pthread_mutex_init(&stack.dataMutex, NULL);
    pthread_mutex_init(&stack.ptrMutex, NULL);
    pthread_cond_init(&stack.hasDataCondVar, NULL);
    #endif

    return stack;
}

/* ******************************************************************************** */

void stackArrayDeinit(struct stackArray *stack){
    stack->p = 0;

    switch(stack->type){
        case STACK_TYPE_INT:
            free(stack->data.integer);
            break;
        case STACK_TYPE_TREE_NODE:
            free(stack->data.treeNode);
            break;
    }

    #ifdef __linux__
    pthread_mutex_destroy(&stack->dataMutex);
    pthread_cond_destroy(&stack->hasDataCondVar);
    #endif
}

/* ******************************************************************************** */

void stackArrayPushInt(struct stackArray *stack, int v){
    #ifdef __linux__
    int result = pthread_mutex_lock(&stack->dataMutex);
    #endif
    
    if(stack->p == stack->currentSize){
        stack->currentSize += stack->chunkSize;
        stack->data.integer = 
            (int*)realloc(stack->data.integer, stack->currentSize * sizeof(int));
    }

    stack->data.integer[stack->p++] = v;

    #ifdef __linux__
    pthread_cond_signal(&stack->hasDataCondVar);
    result = pthread_mutex_unlock(&stack->dataMutex);
    #endif
}

/* ******************************************************************************** */

void stackArrayPushTreeNode(struct stackArray *stack, struct treeNode *tnode){
    #ifdef __linux__
    pthread_mutex_lock(&stack->dataMutex);
    #endif
    
    if(stack->p == stack->currentSize){
        stack->currentSize += stack->chunkSize;
        stack->data.treeNode = (struct treeNode**)realloc(
            stack->data.treeNode,
            stack->currentSize * sizeof(stack->data.treeNode
        ));
    }

    stack->data.treeNode[stack->p++] = tnode;

    #ifdef __linux__
    pthread_cond_signal(&stack->hasDataCondVar);
    pthread_mutex_unlock(&stack->dataMutex);
    #endif
}

/* ******************************************************************************** */

int stackArrayPopInt(struct stackArray *stack){
    #ifdef __linux__
    if(stackArrayIsEmpty(stack))
        pthread_cond_wait(&stack->hasDataCondVar, &stack->dataMutex);

    pthread_mutex_trylock(&stack->dataMutex);
    #endif

    int value = stack->data.integer[--stack->p];

    #ifdef __linux__
    pthread_mutex_unlock(&stack->dataMutex);
    #endif

    return value;
}

/* ******************************************************************************** */

struct treeNode* stackArrayPopTreeNode(struct stackArray *stack){
    #ifdef __linux__
    if(stackArrayIsEmpty(stack))
        pthread_cond_wait(&stack->hasDataCondVar, &stack->dataMutex);
    
    pthread_mutex_lock(&stack->dataMutex); 
    #endif

    struct treeNode* tnode = stack->data.treeNode[--stack->p];

    #ifdef __linux__
    pthread_mutex_unlock(&stack->dataMutex);
    #endif

    return tnode;
}

/* ******************************************************************************** */

int stackArrayIsEmpty(struct stackArray *stack){
    #ifdef __linux__
    pthread_mutex_lock(&stack->ptrMutex);
    #endif
    int empty = !stack->p;

    #ifdef __linux__
    pthread_mutex_unlock(&stack->ptrMutex);
    #endif

    return empty;
}

/* ******************************************************************************** */

int stackArraySize(struct stackArray *stack){
    #ifdef __linux__
    pthread_mutex_lock(&stack->dataMutex);
    #endif
    int size = stack->p > 0 ? stack->p - 1 : 0;

    #ifdef __linux__
    pthread_mutex_unlock(&stack->dataMutex);
    #endif

    return size;
}

/* ******************************************************************************** */