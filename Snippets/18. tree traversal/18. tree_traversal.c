/* ******************************************************************************** */

#include "./18. tree_traversal.h"


/* ******************************************************************************** */

void level_order(struct tree_node* t){
    struct queue_array queue;

    if (!queue_array_init(&queue, sizeof(struct tree_node*), 50))
        return;

    struct container* container = &queue.base;

    if (t != NULL)
        container_put(container, &t);

    while (!container_is_empty(container)) {
        container_get(container, &t);

        visit_tree_node(t);

        if (t->left != NULL)
            container_put(container, &t->left);

        if (t->right != NULL)
            container_put(container, &t->right);
    }

    container_deinit(container);
}

/* ******************************************************************************** */

void pre_order(struct tree_node *t){
    struct stack_array stack;
    stack_array_init(&stack, sizeof(int), 16);

    struct container *container = &stack.base;

    container_put(container, t);

    while(!container_is_empty(container)){
        container_get(container, t);

        visit_tree_node(t);

        if(t->right != NULL)
            container_put(container, t->right);

        if(t->left != NULL)
            container_put(container, t->left);
    }

    container_deinit(container);
}

/* ******************************************************************************** */

void in_order(struct tree_node* t)
{
    struct stack_array stack;

    if (!stack_array_init(&stack, sizeof(struct tree_node*), 16))
        return;

    struct container* container = &stack.base;

    while (t != NULL || !container_is_empty(container)) {
        while (t != NULL) {
            if (!container_put(container, &t)) {
                container_deinit(container);
                return;
            }

            t = t->left;
        }

        container_get(container, &t);

        visit_tree_node(t);

        t = t->right;
    }

    container_deinit(container);
}

/* ******************************************************************************** */

void post_order(struct tree_node* t)
{
    struct stack_array stack;
    struct stack_array output;

    if (!stack_array_init(&stack, sizeof(struct tree_node*), 16))
        return;

    if (!stack_array_init(&output, sizeof(struct tree_node*), 16)) {
        container_deinit(&stack.base);
        return;
    }

    struct container* container = &stack.base;
    struct container* result = &output.base;

    if (t != NULL)
        container_put(container, &t);

    while (!container_is_empty(container)) {
        container_get(container, &t);

        if (!container_put(result, &t)) {
            container_deinit(container);
            container_deinit(result);
            return;
        }

        if (t->left != NULL)
            container_put(container, &t->left);

        if (t->right != NULL)
            container_put(container, &t->right);
    }

    while (!container_is_empty(result)) {
        container_get(result, &t);
        visit_tree_node(t);
    }

    container_deinit(container);
    container_deinit(result);
}

/* ******************************************************************************** */

void pre_order_iterative(struct tree_node* t)
{
    struct stack_array stack;

    if (!stack_array_init(&stack, sizeof(struct tree_node*), 16))
        return;

    struct container* container = &stack.base;

    if (t != NULL)
        container_put(container, &t);

    while (!container_is_empty(container)) {
        container_get(container, &t);

        while (t != NULL) {
            visit_tree_node(t);

            if (t->right != NULL)
                container_put(container, &t->right);

            t = t->left;
        }
    }

    container_deinit(container);
}

/* ******************************************************************************** */

void pre_order_recursive(struct tree_node* t)
{
    if (t != NULL) {
        visit_tree_node(t);
        pre_order_recursive(t->left);
        pre_order_recursive(t->right);
    }
}

/* ******************************************************************************** */

void in_order_recursive(struct tree_node* t)
{
    if (t != NULL) {
        in_order_recursive(t->left);
        visit_tree_node(t);
        in_order_recursive(t->right);
    }
}

/* ******************************************************************************** */