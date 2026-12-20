
/* ******************************************************************************** */

#include "./22. post_order_rr.h"

/* ******************************************************************************** */

void post_order_rr0(struct tree_node* t)
{
    if (t != NULL) {
        post_order_rr0(t->left);
        post_order_rr0(t->right);
        visit_tree_node(t);
    }
}

/* ******************************************************************************** */

void post_order_rr1(struct tree_node* t)
{
    struct stack_array stack;
    struct tree_node* temp;

    if (!stack_array_init(&stack, sizeof(struct tree_node*), 50))
        return;

    struct container* container = &stack.base;

    l:
        if (t == NULL)
            goto r;

        if (!container_put(container, &t))
            goto x;

        t = t->left;
        goto l;

    r:
        if (!container_get(container, &t))
            goto x;

        if (t->right == NULL) {
            if (container_is_empty(container)) {
                visit_tree_node(t);
                goto x;
            }
        }
        else {
            if (!container_put(container, &t))
                goto x;

            temp = t->right;
            t->right = NULL;
            t = temp;
            goto l;
        }

        visit_tree_node(t);
        goto r;

    x:
        container_deinit(container);
        return;
}

/* ******************************************************************************** */
