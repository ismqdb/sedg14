/* ******************************************************************************** */

#ifndef QUEUE_ARRAY_H
#define QUEUE_ARRAY_H

/* ******************************************************************************** */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* ******************************************************************************** */

#include "../00. includes/container/container.h"

/* ******************************************************************************** */

struct queue_array {
    struct container base;

    void* data;

    size_t element_size;
    size_t size;
    size_t capacity;
    size_t chunk_size;

    size_t head;
    size_t tail;
};

/* ******************************************************************************** */

int queue_array_init(
    struct queue_array* queue,
    size_t element_size,
    size_t chunk_size
);

/* ******************************************************************************** */

#endif

/* ******************************************************************************** */