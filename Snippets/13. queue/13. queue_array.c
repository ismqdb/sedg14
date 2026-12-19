
/* ******************************************************************************** */

#include "./13. queue_array.h"

/* ******************************************************************************** */

int queueArrayInit(struct queueArray* queue, size_t elementSize, size_t chunkSize)
{
    if (!queue || elementSize == 0 || chunkSize == 0)
        return 0;

    queue->data = NULL;

    queue->elementSize = elementSize;
    queue->size = 0;
    queue->capacity = 0;
    queue->chunkSize = chunkSize;

    queue->head = 0;
    queue->tail = 0;

    return 1;
}

/* ******************************************************************************** */

int queueArrayPut(struct queueArray* queue, const void* element)
{
    if (!queue || !element || queue->elementSize == 0)
        return 0;

    if (queue->size == queue->capacity) {

        if (queue->chunkSize > SIZE_MAX - queue->capacity)
            return 0;

        size_t newCapacity = queue->capacity + queue->chunkSize;

        if (newCapacity > SIZE_MAX / queue->elementSize)
            return 0;

        void* newData = malloc(newCapacity * queue->elementSize);

        if (!newData)
            return 0;

        for (size_t i = 0; i < queue->size; i++) {

            size_t index = (queue->head + i) % queue->capacity;

            memcpy(
                (char*)newData + i * queue->elementSize,
                (char*)queue->data + index * queue->elementSize,
                queue->elementSize
            );
        }

        free(queue->data);

        queue->data = newData;
        queue->capacity = newCapacity;

        queue->head = 0;
        queue->tail = queue->size;
    }

    memcpy(
        (char*)queue->data + queue->tail * queue->elementSize,
        element,
        queue->elementSize
    );

    queue->tail = (queue->tail + 1) % queue->capacity;
    queue->size++;

    return 1;
}

/* ******************************************************************************** */

int queueArrayGet(struct queueArray* queue, void* element)
{
    if (!queue || !element || queue->size == 0)
        return 0;

    memcpy(
        element,
        (char*)queue->data + queue->head * queue->elementSize,
        queue->elementSize
    );

    queue->head = (queue->head + 1) % queue->capacity;
    queue->size--;

    return 1;
}

/* ******************************************************************************** */

void queueArrayDeinit(struct queueArray* queue)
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

int queueArrayIsEmpty(struct queueArray* queue)
{
    if (!queue)
        return 1;

    return queue->size == 0;
}

/* ******************************************************************************** */

size_t queueArraySize(struct queueArray* queue)
{
    if (!queue)
        return 0;

    return queue->size;
}

/* ******************************************************************************** */
