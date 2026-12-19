
/* ******************************************************************************** */

#ifndef STACK_ARRAY_H
#define STACK_ARRAY_H

/* ******************************************************************************** */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#ifdef __linux__
    #include <pthread.h>
#endif

/* ******************************************************************************** */

struct stackArray {
    void* data;

    size_t elementSize;
    size_t size;
    size_t capacity;
    size_t chunkSize;

    #ifdef __linux__
        pthread_mutex_t dataMutex;
        pthread_cond_t hasDataCondVar;
    #endif
};

/* ******************************************************************************** */

int stackArrayInit(struct stackArray*, size_t, size_t);

/* ******************************************************************************** */

int stackArrayPush(struct stackArray*, const void*);

/* ******************************************************************************** */

int stackArrayPop(struct stackArray*, void*);

/* ******************************************************************************** */

int stackArrayIsEmpty(struct stackArray*);

/* ******************************************************************************** */

size_t stackArraySize(struct stackArray*);

/* ******************************************************************************** */

void stackArrayDeinit(struct stackArray*);

/* ******************************************************************************** */

#endif

/* ******************************************************************************** */