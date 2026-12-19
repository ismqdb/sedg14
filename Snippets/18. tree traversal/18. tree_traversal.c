/* ******************************************************************************** */

#include "./18. tree_traversal.h"

/* ******************************************************************************** */

void level_order(struct tree_node* t){
    struct queue_array queue;

    if (!queue_array_init(&queue, sizeof(struct tree_node*), 50))
        return;

    if (t != NULL)
        queue_array_put(&queue, &t);

    while (!queue_array_is_empty(&queue)) {
        queue_array_get(&queue, &t);

        visit_tree_node(t);

        if (t->left != NULL)
            queue_array_put(&queue, &t->left);

        if (t->right != NULL)
            queue_array_put(&queue, &t->right);
    }

    queue_array_deinit(&queue);
}

/* ******************************************************************************** */

void pre_order(struct tree_node *t){
    struct stack_array stack;
    stack_array_init(&stack, sizeof(int), 16);

    stack_array_push(&stack, t);

    while(!stack_array_is_empty(&stack)){
        stack_array_pop(&stack, t);

        visit_tree_node(t);

        if(t->right != NULL)
            stack_array_push(&stack, t->right);

        if(t->left != NULL)
            stack_array_push(&stack, t->left);
    }

    stack_array_deinit(&stack);
}

/* ******************************************************************************** */

void in_order(struct tree_node *t){
    struct stack_array stack;
    stack_array_init(&stack, sizeof(int), 16);
    struct tree_node *temp;
    
    do {
        if(t->left != NULL){
            temp = t->left;
            t->left = NULL;
            stack_array_push(&stack, t);
            t = temp;
        } else {
            visit_tree_node(t);
            stack_array_pop(&stack, t);
            
            if(t->right != NULL){
                stack_array_push(&stack, t->right);
                t->right = NULL;
            }
        }
    } while(!stack_array_is_empty(&stack));

    visit_tree_node(t);
    stack_array_deinit(&stack);
}

/* ******************************************************************************** */

void post_order(struct tree_node *t){
    struct stack_array stack;
    stack_array_init(&stack, sizeof(int), 16);
    struct tree_node *temp;

    do {
        if(t->left != NULL && t->right != NULL){
            temp = t->right;
            t->right = NULL;
            stack_array_push(&stack, t);
            stack_array_push(&stack, temp);
            t = t->left;
        } else {
            visit_tree_node(t);
            stack_array_pop(&stack, t);
        }
    } while(!stack_array_is_empty(&stack));

    visit_tree_node(t);

    stack_array_deinit(&stack);
}

/* ******************************************************************************** */

void pre_order_iterative(struct tree_node *t){
    struct stack_array stack;
    stack_array_init(&stack, sizeof(int), 16);

    stack_array_push(&stack, t);

    while(!stack_array_is_empty(&stack)){
        stack_array_pop(&stack, t);

        while(t != NULL){
            visit_tree_node(t);
            stack_array_push(&stack, t->right);
            t = t->left;
        }
    }
}

/* ******************************************************************************** */

void pre_order_recursive(struct tree_node *t){
    if(t != NULL){
        visit_tree_node(t);
        pre_order_recursive(t->left);
        pre_order_recursive(t->right);
    }
}

/* ******************************************************************************** */

void in_order_recursive(struct tree_node *t){
    if(t != NULL){
        in_order_recursive(t->left);
        visit_tree_node(t);
        in_order_recursive(t->right);
    }
}

/* ******************************************************************************** */