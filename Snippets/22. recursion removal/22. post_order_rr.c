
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

    l:
        if (t == NULL)
            goto r;

        stack_array_push(&stack, &t);
        t = t->left;
        goto l;

    r:
        if (!stack_array_pop(&stack, &t))
            goto x;

        if (t->right == NULL) {
            if (stack_array_is_empty(&stack)) {
                visit_tree_node(t);
                goto x;
            }
        }
        else {
            stack_array_push(&stack, &t);
            temp = t->right;
            t->right = NULL;
            t = temp;
            goto l;
        }

        visit_tree_node(t);
        goto r;

    x:
        stack_array_deinit(&stack);
        return;
}

/* ******************************************************************************** */
