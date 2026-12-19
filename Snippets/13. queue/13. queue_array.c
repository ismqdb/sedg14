
/* ******************************************************************************** */

#include "./13. queue_array.h"

/* ******************************************************************************** */

int queue_array_init(struct queue_array* queue, size_t element_size, size_t chunk_size)
{
    if (!queue || element_size == 0 || chunk_size == 0)
        return 0;

    queue->data = NULL;

    queue->element_size = element_size;
    queue->size = 0;
    queue->capacity = 0;
    queue->chunk_size = chunk_size;

    queue->head = 0;
    queue->tail = 0;

    return 1;
}

/* ******************************************************************************** */

int queue_array_put(struct queue_array* queue, const void* element)
{
    if (!queue || !element || queue->element_size == 0)
        return 0;

    if (queue->size == queue->capacity) {

        if (queue->chunk_size > SIZE_MAX - queue->capacity)
            return 0;

        size_t new_capacity = queue->capacity + queue->chunk_size;

        if (new_capacity > SIZE_MAX / queue->element_size)
            return 0;

        void* new_data = malloc(new_capacity * queue->element_size);

        if (!new_data)
            return 0;

        for (size_t i = 0; i < queue->size; i++) {

            size_t index = (queue->head + i) % queue->capacity;

            memcpy(
                (char*)new_data + i * queue->element_size,
                (char*)queue->data + index * queue->element_size,
                queue->element_size
            );
        }

        free(queue->data);

        queue->data = new_data;
        queue->capacity = new_capacity;

        queue->head = 0;
        queue->tail = queue->size;
    }

    memcpy(
        (char*)queue->data + queue->tail * queue->element_size,
        element,
        queue->element_size
    );

    queue->tail = (queue->tail + 1) % queue->capacity;
    queue->size++;

    return 1;
}

/* ******************************************************************************** */

int queue_array_get(struct queue_array* queue, void* element)
{
    if (!queue || !element || queue->size == 0)
        return 0;

    memcpy(
        element,
        (char*)queue->data + queue->head * queue->element_size,
        queue->element_size
    );

    queue->head = (queue->head + 1) % queue->capacity;
    queue->size--;

    return 1;
}

/* ******************************************************************************** */

void queue_array_deinit(struct queue_array* queue)
{
    if (!queue)
        return;

    free(queue->data);

    queue->data = NULL;

    queue->size = 0;
    queue->capacity = 0;

    queue->head = 0;
    queue->tail = 0;
}

/* ******************************************************************************** */

int queue_array_is_empty(struct queue_array* queue)
{
    if (!queue)
        return 1;

    return queue->size == 0;
}

/* ******************************************************************************** */

size_t queue_array_size(struct queue_array* queue)
{
    if (!queue)
        return 0;

    return queue->size;
}

/* ******************************************************************************** */
