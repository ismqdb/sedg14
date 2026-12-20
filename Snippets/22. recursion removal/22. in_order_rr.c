
/* ******************************************************************************** */

#include "./22. in_order_rr.h"

/* ******************************************************************************** */

void in_order_rr0(struct tree_node* t)
{
    if (t != NULL) {
        in_order_rr0(t->left);
        visit_tree_node(t);
        in_order_rr0(t->right);
    }
}

/* ******************************************************************************** */

void in_order_rr1(struct tree_node* t)
{
    struct stack_array stack;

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

        visit_tree_node(t);

        if (t->right == NULL) {
            if (container_is_empty(container))
                goto x;
        }
        else {
            t = t->right;
            goto l;
        }

        goto r;

    x:
        container_deinit(container);
        return;
}

/* ******************************************************************************** */
