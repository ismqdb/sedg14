
/* ******************************************************************************** */

#include "./13. queue_array.h"

/* ******************************************************************************** */

static int queue_array_put_impl(
    struct container* container,
    const void* element
);

static int queue_array_get_impl(
    struct container* container,
    void* element
);

static int queue_array_is_empty_impl(
    struct container* container
);

static size_t queue_array_size_impl(
    struct container* container
);

static void queue_array_deinit_impl(
    struct container* container
);

/* ******************************************************************************** */

static const struct container_vtable queue_array_vtable = {
    .put = queue_array_put_impl,
    .get = queue_array_get_impl,
    .is_empty = queue_array_is_empty_impl,
    .size = queue_array_size_impl,
    .deinit = queue_array_deinit_impl
};

/* ******************************************************************************** */

int queue_array_init(
    struct queue_array* queue,
    size_t element_size,
    size_t chunk_size
) {
    if (queue == NULL || element_size == 0 || chunk_size == 0)
        return 0;

    queue->base.vtable = &queue_array_vtable;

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

static int queue_array_put_impl(
    struct container* container,
    const void* element
) {
    if (container == NULL || element == NULL)
        return 0;

    struct queue_array* queue = (struct queue_array*)container;

    if (queue->size == queue->capacity) {
        if (queue->capacity > SIZE_MAX - queue->chunk_size)
            return 0;

        size_t new_capacity = queue->capacity + queue->chunk_size;

        if (new_capacity > SIZE_MAX / queue->element_size)
            return 0;

        void* new_data = malloc(new_capacity * queue->element_size);

        if (new_data == NULL)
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

    void* destination = (char*)queue->data +
        queue->tail * queue->element_size;

    memcpy(destination, element, queue->element_size);

    queue->tail = (queue->tail + 1) % queue->capacity;
    queue->size++;

    return 1;
}

/* ******************************************************************************** */

static int queue_array_get_impl(
    struct container* container,
    void* element
) {
    if (container == NULL || element == NULL)
        return 0;

    struct queue_array* queue = (struct queue_array*)container;

    if (queue->size == 0)
        return 0;

    void* source = (char*)queue->data +
        queue->head * queue->element_size;

    memcpy(element, source, queue->element_size);

    queue->head = (queue->head + 1) % queue->capacity;
    queue->size--;

    return 1;
}

/* ******************************************************************************** */

static int queue_array_is_empty_impl(
    struct container* container
) {
    if (container == NULL)
        return 1;

    struct queue_array* queue = (struct queue_array*)container;

    return queue->size == 0;
}

/* ******************************************************************************** */

static size_t queue_array_size_impl(
    struct container* container
) {
    if (container == NULL)
        return 0;

    struct queue_array* queue = (struct queue_array*)container;

    return queue->size;
}

/* ******************************************************************************** */

static void queue_array_deinit_impl(
    struct container* container
) {
    if (container == NULL)
        return;

    struct queue_array* queue = (struct queue_array*)container;

    free(queue->data);

    queue->data = NULL;

    queue->element_size = 0;
    queue->size = 0;
    queue->capacity = 0;
    queue->chunk_size = 0;

    queue->head = 0;
    queue->tail = 0;

    queue->base.vtable = NULL;
}

/* ******************************************************************************** */
