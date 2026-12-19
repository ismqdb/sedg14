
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

    l:
        if (t == NULL)
            goto s;

        visit_tree_node(t);
        stack_array_push(&stack, &t->right);
        t = t->left;
        goto l;

    s:
        if (stack_array_is_empty(&stack))
            goto x;

        stack_array_pop(&stack, &t);
        goto l;

    x:
        stack_array_deinit(&stack);
}

/* ******************************************************************************** */

void pre_order_rr3(struct tree_node* t)
{
    struct stack_array stack;

    if (!stack_array_init(&stack, sizeof(struct tree_node*), 50))
        return;

    l:
        while (t != NULL) {
            visit_tree_node(t);
            stack_array_push(&stack, &t->right);
            t = t->left;
        }

        if (stack_array_is_empty(&stack))
            goto x;

        stack_array_pop(&stack, &t);
        goto l;

    x:
        stack_array_deinit(&stack);
}

/* ******************************************************************************** */

void pre_order_rr4(struct tree_node* t)
{
    struct stack_array stack;

    if (!stack_array_init(&stack, sizeof(struct tree_node*), 50))
        return;

    stack_array_push(&stack, &t);

    while (!stack_array_is_empty(&stack)) {
        stack_array_pop(&stack, &t);

        while (t != NULL) {
            visit_tree_node(t);
            stack_array_push(&stack, &t->right);
            t = t->left;
        }
    }

    stack_array_deinit(&stack);
}

/* ******************************************************************************** */
