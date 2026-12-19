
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

    l:
        if (t == NULL)
            goto r;

        stack_array_push(&stack, &t);
        t = t->left;
        goto l;

    r:
        if (!stack_array_pop(&stack, &t))
            goto x;

        visit_tree_node(t);

        if (t->right == NULL) {
            if (stack_array_is_empty(&stack))
                goto x;
        }
        else {
            t = t->right;
            goto l;
        }

        goto r;

    x:
        stack_array_deinit(&stack);
        return;
}

/* ******************************************************************************** */
