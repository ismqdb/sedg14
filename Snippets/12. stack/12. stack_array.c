
/* ******************************************************************************** */

#include "12. stack_array.h"

/* ******************************************************************************** */

int stack_array_init(struct stack_array* stack, size_t element_size, size_t chunk_size){
    if (!stack || element_size == 0 || chunk_size == 0)
        return 0;

    stack->data = NULL;
    stack->element_size = element_size;
    stack->size = 0;
    stack->capacity = 0;
    stack->chunk_size = chunk_size;

    #ifdef __linux__

        if (pthread_mutex_init(&stack->data_mutex, NULL) != 0)
            return 0;

        if (pthread_cond_init(&stack->has_data_cond_var, NULL) != 0) {
            pthread_mutex_destroy(&stack->data_mutex);
            return 0;
        }

    #endif

    return 1;
}


/* ******************************************************************************** */

int stack_array_push(struct stack_array* stack, const void* element){
    if (!stack || !element)
        return 0;

    #ifdef __linux__
        pthread_mutex_lock(&stack->data_mutex);
    #endif

    if (stack->size == stack->capacity) {

        if (stack->chunk_size > SIZE_MAX - stack->capacity)
            goto failure;

        size_t new_capacity = stack->capacity + stack->chunk_size;

        if (new_capacity > SIZE_MAX / stack->element_size)
            goto failure;

        void* new_data = realloc(
            stack->data,
            new_capacity * stack->element_size
        );

        if (!new_data)
            goto failure;

        stack->data = new_data;
        stack->capacity = new_capacity;
    }

    void* destination =
        (char*)stack->data +
        stack->size * stack->element_size;

    memcpy(destination, element, stack->element_size);

    stack->size++;

    #ifdef __linux__
        pthread_cond_signal(&stack->has_data_cond_var);
        pthread_mutex_unlock(&stack->data_mutex);
    #endif

    return 1;

failure:

    #ifdef __linux__
        pthread_mutex_unlock(&stack->data_mutex);
    #endif

    return 0;
}

/* ******************************************************************************** */

int stack_array_pop(struct stack_array* stack, void* element){
    if (!stack || !element)
        return 0;

    #ifdef __linux__
        pthread_mutex_lock(&stack->data_mutex);
    #endif

    if (stack->size == 0) {

        #ifdef __linux__
            pthread_mutex_unlock(&stack->data_mutex);
        #endif

        return 0;
    }

    stack->size--;

    void* source =
        (char*)stack->data +
        stack->size * stack->element_size;

    memcpy(element, source, stack->element_size);

    #ifdef __linux__
        pthread_mutex_unlock(&stack->data_mutex);
    #endif

    return 1;
}

/* ******************************************************************************** */

#ifdef __linux__

int stack_array_wait_pop(struct stack_array* stack, void* element){
    if (!stack || !element)
        return 0;

    pthread_mutex_lock(&stack->data_mutex);

    while (stack->size == 0) {
        pthread_cond_wait(
            &stack->has_data_cond_var,
            &stack->data_mutex
        );
    }

    stack->size--;

    void* source =
        (char*)stack->data +
        stack->size * stack->element_size;

    memcpy(element, source, stack->element_size);

    pthread_mutex_unlock(&stack->data_mutex);

    return 1;
}

#endif

/* ******************************************************************************** */

int stack_array_is_empty(struct stack_array* stack){
    if (!stack)
        return 1;

    #ifdef __linux__
        pthread_mutex_lock(&stack->data_mutex);
    #endif

    int empty = (stack->size == 0);

    #ifdef __linux__
        pthread_mutex_unlock(&stack->data_mutex);
    #endif

    return empty;
}

/* ******************************************************************************** */

size_t stack_array_size(struct stack_array* stack){
    if (!stack)
        return 0;

    #ifdef __linux__
        pthread_mutex_lock(&stack->data_mutex);
    #endif

    size_t size = stack->size;

    #ifdef __linux__
        pthread_mutex_unlock(&stack->data_mutex);
    #endif

    return size;
}

/* ******************************************************************************** */

void stack_array_deinit(struct stack_array* stack){
    if (!stack)
        return;

    #ifdef __linux__
        pthread_mutex_lock(&stack->data_mutex);
    #endif

    free(stack->data);

    stack->data = NULL;
    stack->size = 0;
    stack->capacity = 0;

    #ifdef __linux__
        pthread_mutex_unlock(&stack->data_mutex);

        pthread_cond_destroy(&stack->has_data_cond_var);
        pthread_mutex_destroy(&stack->data_mutex);
    #endif
}

/* ******************************************************************************** */