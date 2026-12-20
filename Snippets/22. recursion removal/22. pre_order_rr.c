
/* ******************************************************************************** */

#include "./22. pre_order_rr.h"

/* ******************************************************************************** */

void pre_order_rr0(struct tree_node* t)
{
    if (t != NULL) {
        visit_tree_node(t);
        pre_order_rr0(t->left);
        pre_order_rr0(t->right);
    }
}

/* ******************************************************************************** */

void pre_order_rr1(struct tree_node* t)
{
    l:
        if (t == NULL)
            goto x;

        visit_tree_node(t);
        pre_order_rr1(t->left);
        t = t->right;
        goto l;

    x:
        ;
}

/* ******************************************************************************** */

void pre_order_rr2(struct tree_node* t)
{
    struct stack_array stack;

    if (!stack_array_init(&stack, sizeof(struct tree_node*), 50))
        return;

    struct container* container = &stack.base;

    l:
        if (t == NULL)
            goto s;

        visit_tree_node(t);

        if (!container_put(container, &t->right))
            goto x;

        t = t->left;
        goto l;

    s:
        if (container_is_empty(container))
            goto x;

        container_get(container, &t);
        goto l;

    x:
        container_deinit(container);
}

/* ******************************************************************************** */

void pre_order_rr3(struct tree_node* t)
{
    struct stack_array stack;

    if (!stack_array_init(&stack, sizeof(struct tree_node*), 50))
        return;

    struct container* container = &stack.base;

    l:
        while (t != NULL) {
            visit_tree_node(t);

            if (!container_put(container, &t->right))
                goto x;

            t = t->left;
        }

        if (container_is_empty(container))
            goto x;

        container_get(container, &t);
        goto l;

    x:
        container_deinit(container);
}

/* ******************************************************************************** */

void pre_order_rr4(struct tree_node* t)
{
    struct stack_array stack;

    if (!stack_array_init(&stack, sizeof(struct tree_node*), 50))
        return;

    struct container* container = &stack.base;

    if (t != NULL && !container_put(container, &t))
        goto x;

    while (!container_is_empty(container)) {
        container_get(container, &t);

        while (t != NULL) {
            visit_tree_node(t);

            if (t->right != NULL &&
                !container_put(container, &t->right))
                goto x;

            t = t->left;
        }
    }

    x:
        container_deinit(container);
}

/* ******************************************************************************** */
