/* ******************************************************************************** */

#include "./12. stack_array.h"

/* ******************************************************************************** */

static int stack_array_put_impl(
    struct container* container,
    const void* element
);

static int stack_array_get_impl(
    struct container* container,
    void* element
);

static int stack_array_is_empty_impl(
    struct container* container
);

static size_t stack_array_size_impl(
    struct container* container
);

static void stack_array_deinit_impl(
    struct container* container
);

/* ******************************************************************************** */

static const struct container_vtable stack_array_vtable = {
    .put = stack_array_put_impl,
    .get = stack_array_get_impl,
    .is_empty = stack_array_is_empty_impl,
    .size = stack_array_size_impl,
    .deinit = stack_array_deinit_impl
};

/* ******************************************************************************** */

int stack_array_init(
    struct stack_array* stack,
    size_t element_size,
    size_t chunk_size
) {
    if (stack == NULL || element_size == 0 || chunk_size == 0)
        return 0;

    stack->base.vtable = &stack_array_vtable;

    stack->data = NULL;

    stack->element_size = element_size;
    stack->size = 0;
    stack->capacity = 0;
    stack->chunk_size = chunk_size;

    return 1;
}

/* ******************************************************************************** */

static int stack_array_put_impl(
    struct container* container,
    const void* element
) {
    if (container == NULL || element == NULL)
        return 0;

    struct stack_array* stack = (struct stack_array*)container;

    if (stack->size == stack->capacity) {
        if (stack->capacity > SIZE_MAX - stack->chunk_size)
            return 0;

        size_t new_capacity = stack->capacity + stack->chunk_size;

        if (new_capacity > SIZE_MAX / stack->element_size)
            return 0;

        void* new_data = realloc(
            stack->data,
            new_capacity * stack->element_size
        );

        if (new_data == NULL)
            return 0;

        stack->data = new_data;
        stack->capacity = new_capacity;
    }

    void* destination = (char*)stack->data +
        stack->size * stack->element_size;

    memcpy(destination, element, stack->element_size);

    stack->size++;

    return 1;
}

/* ******************************************************************************** */

static int stack_array_get_impl(
    struct container* container,
    void* element
) {
    if (container == NULL || element == NULL)
        return 0;

    struct stack_array* stack = (struct stack_array*)container;

    if (stack->size == 0)
        return 0;

    stack->size--;

    void* source = (char*)stack->data +
        stack->size * stack->element_size;

    memcpy(element, source, stack->element_size);

    return 1;
}

/* ******************************************************************************** */

static int stack_array_is_empty_impl(
    struct container* container
) {
    if (container == NULL)
        return 1;

    struct stack_array* stack = (struct stack_array*)container;

    return stack->size == 0;
}

/* ******************************************************************************** */

static size_t stack_array_size_impl(
    struct container* container
) {
    if (container == NULL)
        return 0;

    struct stack_array* stack = (struct stack_array*)container;

    return stack->size;
}

/* ******************************************************************************** */

static void stack_array_deinit_impl(
    struct container* container
) {
    if (container == NULL)
        return;

    struct stack_array* stack = (struct stack_array*)container;

    free(stack->data);

    stack->data = NULL;

    stack->element_size = 0;
    stack->size = 0;
    stack->capacity = 0;
    stack->chunk_size = 0;

    stack->base.vtable = NULL;
}

/* ******************************************************************************** */