/* ******************************************************************************** */

#include "./parse_tree.h"

/* ******************************************************************************** */

struct tree_node* build_parse_tree(){
    struct tree_node *x;
    char c;

    struct stack_array stack;
    stack_array_init(&stack, sizeof(int), 16);

    struct container *container = &stack.base;

    while(1){
        c = getchar();

        if(c == EOF || c == '\n')
            break;

        if(c == '(' || c == ')' || c == ' ')
            continue;

        x = tree_node_init_char(c);

        if(c == '+' || c == '*'){
            if(!container_is_empty(container)){
                container_get(container, &x->right);
            }
            if(!container_is_empty(container)){
                container_get(container, &x->left);
            }
        }

        container_put(container, &x);
    }

    struct tree_node *return_value;
    container_get(container, &return_value);
    return return_value;
}

/* ******************************************************************************** */