/* ******************************************************************************** */

#include "./parse_tree.h"

/* ******************************************************************************** */

struct tree_node* build_parse_tree(){
    struct tree_node *x;
    char c;

    struct stack_array stack;
    stack_array_init(&stack, sizeof(int), 16);

    while(1){
        c = getchar();

        if(c == EOF || c == '\n')
            break;

        if(c == '(' || c == ')' || c == ' ')
            continue;

        x = tree_node_init_char(c);

        if(c == '+' || c == '*'){
            if(!stack_array_is_empty(&stack)){
                stack_array_pop(&stack, &x->right);
            }
            if(!stack_array_is_empty(&stack)){
                stack_array_pop(&stack, &x->left);
            }
        }

        stack_array_push(&stack, &x);
    }

    struct tree_node *return_value;
    stack_array_pop(&stack, return_value);
    return return_value;
}

/* ******************************************************************************** */