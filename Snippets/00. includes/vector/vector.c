/* ******************************************************************************** */

#include "vector.h"

/* ******************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

/* ******************************************************************************** */

/* Create a new vector */
struct vector* vector_new(size_t element_size){
    if (element_size == 0)
        return NULL;

    struct vector* vec = malloc(sizeof(struct vector));

    if (!vec)
        return NULL;

    vec->data = NULL;
    vec->element_size = element_size;
    vec->length = 0;
    vec->capacity = 0;

    return vec;
}

/* ******************************************************************************** */

/* Append an element */
bool vector_push(struct vector* vec, const void* element){
    if (!vec || !element)
        return false;

    if (vec->length == vec->capacity) {
        size_t new_capacity =
            vec->capacity == 0 ? 4 : vec->capacity * 2;

        if (new_capacity > SIZE_MAX / vec->element_size)
            return false;

        void* new_data = realloc(
            vec->data,
            new_capacity * vec->element_size
        );

        if (!new_data)
            return false;

        vec->data = new_data;
        vec->capacity = new_capacity;
    }

    void* destination =
        (char *)vec->data +
        vec->length * vec->element_size;

    memcpy(destination, element, vec->element_size);

    vec->length++;

    return true;
}

/* ******************************************************************************** */

/* Retrieve an element */
void* vector_get(struct vector* vec, size_t index){
    if (!vec || index >= vec->length)
        return NULL;

    return (char*)vec->data +
           index * vec->element_size;
}

/* ******************************************************************************** */

/* Destroy the vector */
void vector_free(struct vector *vec){
    if (!vec)
        return;

    free(vec->data);
    free(vec);
}

/* ******************************************************************************** */