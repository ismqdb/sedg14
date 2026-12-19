/* ******************************************************************************** */

#include "./container.h"

/* ******************************************************************************** */

int container_put(struct container* container, const void* element){
    if (container == NULL || container->vtable == NULL ||
        container->vtable->put == NULL)
        return 0;

    return container->vtable->put(container, element);
}

/* ******************************************************************************** */

int container_get(struct container* container, void* element){
    if (container == NULL || container->vtable == NULL ||
        container->vtable->get == NULL)
        return 0;

    return container->vtable->get(container, element);
}

/* ******************************************************************************** */

int container_is_empty(struct container* container){
    if (container == NULL || container->vtable == NULL ||
        container->vtable->is_empty == NULL)
        return 1;

    return container->vtable->is_empty(container);
}

/* ******************************************************************************** */

size_t container_size(struct container* container){
    if (container == NULL || container->vtable == NULL ||
        container->vtable->size == NULL)
        return 0;

    return container->vtable->size(container);
}

/* ******************************************************************************** */

void container_deinit(struct container* container){
    if (container == NULL || container->vtable == NULL ||
        container->vtable->deinit == NULL)
        return;

    container->vtable->deinit(container);
}

/* ******************************************************************************** */