
/* ******************************************************************************** */

#include "12. stack_array.h"

/* ******************************************************************************** */

int stackArrayInit(struct stackArray* stack, size_t elementSize, size_t chunkSize){
    if (!stack || elementSize == 0 || chunkSize == 0)
        return 0;

    stack->data = NULL;
    stack->elementSize = elementSize;
    stack->size = 0;
    stack->capacity = 0;
    stack->chunkSize = chunkSize;

    #ifdef __linux__

        if (pthread_mutex_init(&stack->dataMutex, NULL) != 0)
            return 0;

        if (pthread_cond_init(&stack->hasDataCondVar, NULL) != 0) {
            pthread_mutex_destroy(&stack->dataMutex);
            return 0;
        }

    #endif

    return 1;
}


/* ******************************************************************************** */

int stackArrayPush(struct stackArray* stack, const void* element){
    if (!stack || !element)
        return 0;

    #ifdef __linux__
        pthread_mutex_lock(&stack->dataMutex);
    #endif

    if (stack->size == stack->capacity) {

        if (stack->chunkSize > SIZE_MAX - stack->capacity)
            goto failure;

        size_t newCapacity = stack->capacity + stack->chunkSize;

        if (newCapacity > SIZE_MAX / stack->elementSize)
            goto failure;

        void* newData = realloc(
            stack->data,
            newCapacity * stack->elementSize
        );

        if (!newData)
            goto failure;

        stack->data = newData;
        stack->capacity = newCapacity;
    }

    void* destination =
        (char*)stack->data +
        stack->size * stack->elementSize;

    memcpy(destination, element, stack->elementSize);

    stack->size++;

    #ifdef __linux__
        pthread_cond_signal(&stack->hasDataCondVar);
        pthread_mutex_unlock(&stack->dataMutex);
    #endif

    return 1;

failure:

    #ifdef __linux__
        pthread_mutex_unlock(&stack->dataMutex);
    #endif

    return 0;
}

/* ******************************************************************************** */

int stackArrayPop(struct stackArray* stack, void* element){
    if (!stack || !element)
        return 0;

    #ifdef __linux__
        pthread_mutex_lock(&stack->dataMutex);
    #endif

    if (stack->size == 0) {

        #ifdef __linux__
            pthread_mutex_unlock(&stack->dataMutex);
        #endif

        return 0;
    }

    stack->size--;

    void* source =
        (char*)stack->data +
        stack->size * stack->elementSize;

    memcpy(element, source, stack->elementSize);

    #ifdef __linux__
        pthread_mutex_unlock(&stack->dataMutex);
    #endif

    return 1;
}

/* ******************************************************************************** */

#ifdef __linux__

int stackArrayWaitPop(struct stackArray* stack, void* element){
    if (!stack || !element)
        return 0;

    pthread_mutex_lock(&stack->dataMutex);

    while (stack->size == 0) {
        pthread_cond_wait(
            &stack->hasDataCondVar,
            &stack->dataMutex
        );
    }

    stack->size--;

    void* source =
        (char*)stack->data +
        stack->size * stack->elementSize;

    memcpy(element, source, stack->elementSize);

    pthread_mutex_unlock(&stack->dataMutex);

    return 1;
}

#endif

/* ******************************************************************************** */

int stackArrayIsEmpty(struct stackArray* stack){
    if (!stack)
        return 1;

    #ifdef __linux__
        pthread_mutex_lock(&stack->dataMutex);
    #endif

    int empty = (stack->size == 0);

    #ifdef __linux__
        pthread_mutex_unlock(&stack->dataMutex);
    #endif

    return empty;
}

/* ******************************************************************************** */

size_t stackArraySize(struct stackArray* stack){
    if (!stack)
        return 0;

    #ifdef __linux__
        pthread_mutex_lock(&stack->dataMutex);
    #endif

    size_t size = stack->size;

    #ifdef __linux__
        pthread_mutex_unlock(&stack->dataMutex);
    #endif

    return size;
}

/* ******************************************************************************** */

void stackArrayDeinit(struct stackArray* stack){
    if (!stack)
        return;

    #ifdef __linux__
        pthread_mutex_lock(&stack->dataMutex);
    #endif

    free(stack->data);

    stack->data = NULL;
    stack->size = 0;
    stack->capacity = 0;

    #ifdef __linux__
        pthread_mutex_unlock(&stack->dataMutex);

        pthread_cond_destroy(&stack->hasDataCondVar);
        pthread_mutex_destroy(&stack->dataMutex);
    #endif
}

/* ******************************************************************************** */