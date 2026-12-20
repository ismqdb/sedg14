
/* ******************************************************************************** */

#include "./19. fibonacci.h"

#include <stdlib.h>

/* ******************************************************************************** */

int fibonacci_iterative(int n)
{
    if (n < 0)
        return -1;

    int* array = malloc((n + 2) * sizeof(int));

    if (array == NULL)
        return -1;

    array[0] = array[1] = 1;

    for (int i = 2; i <= n; i++)
        array[i] = array[i - 1] + array[i - 2];

    int result = array[n];

    free(array);

    return result;
}

/* ******************************************************************************** */

int fibonacci_recursive(int n)
{
    if (n < 0)
        return -1;

    if (n <= 1)
        return 1;

    return fibonacci_recursive(n - 1) + fibonacci_recursive(n - 2);
}

/* ******************************************************************************** */

int fibonacci_rr1(int n)
{
    if (n < 0)
        return -1;

    if (n <= 1)
        return 1;

    struct stack_array stack;

    if (!stack_array_init(&stack, sizeof(int), 16))
        return -1;

    struct container* container = &stack.base;

    for (int i = n; i >= 2; i--) {
        if (!container_put(container, &i)) {
            container_deinit(container);
            return -1;
        }
    }

    int x = 1;

    if (!container_put(container, &x)) {
        container_deinit(container);
        return -1;
    }

    while (container_size(container) > 1) {
        int n1;
        int n2;

        container_get(container, &n1);
        container_get(container, &n2);

        int n3 = n1 + n2;

        if (!container_put(container, &n3)) {
            container_deinit(container);
            return -1;
        }
    }

    int result;

    container_get(container, &result);

    container_deinit(container);

    return result;
}

/* ******************************************************************************** */

int fibonacci_rr2(int n)
{
    if (n < 0)
        return -1;

    if (n <= 1)
        return 1;

    struct stack_array stack;

    if (!stack_array_init(&stack, sizeof(int), 16))
        return -1;

    struct container* container = &stack.base;

    int* array = malloc((n + 2) * sizeof(int));

    if (array == NULL) {
        container_deinit(container);
        return -1;
    }

    for (int i = n; i >= 2; i--) {
        if (!container_put(container, &i)) {
            free(array);
            container_deinit(container);
            return -1;
        }
    }

    array[0] = 1;
    array[1] = 1;

    for (int i = 2; !container_is_empty(container); i++) {
        int n1;

        container_get(container, &n1);

        array[i] = n1 + array[i - 1];
    }

    int result = array[n];

    free(array);

    container_deinit(container);

    return result;
}

/* ******************************************************************************** */

int fibonacci_rr3(void)
{

}

/* ******************************************************************************** */
