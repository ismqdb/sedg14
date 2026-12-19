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

struct stack_array {
    void* data;

    size_t element_size;
    size_t size;
    size_t capacity;
    size_t chunk_size;

    #ifdef __linux__
        pthread_mutex_t data_mutex;
        pthread_cond_t has_data_cond_var;
    #endif
};

/* ******************************************************************************** */

int stack_array_init(struct stack_array*, size_t, size_t);

/* ******************************************************************************** */

int stack_array_push(struct stack_array*, const void*);

/* ******************************************************************************** */

int stack_array_pop(struct stack_array*, void*);

/* ******************************************************************************** */

int stack_array_is_empty(struct stack_array*);

/* ******************************************************************************** */

size_t stack_array_size(struct stack_array*);

/* ******************************************************************************** */

void stack_array_deinit(struct stack_array*);

/* ******************************************************************************** */

#endif

/* ******************************************************************************** */