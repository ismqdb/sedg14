/* ******************************************************************************** */

#include "./postfix.h"

/* ******************************************************************************** */

struct vector get_postfix(){
    char c;
    char elem;

    struct stack_ll stack = stack_ll_init();
    struct vector *vector = vector_new(sizeof(char));

    while(1){
        int read_result = scanf("%1c", &c);
        if(read_result == EOF || c == '\n')
            break;

        if(c == ')'){
            elem = (char)stack_ll_pop(&stack);
            vector_push(vector, &elem);           
        }

        if(c == '+')
            stack_ll_push(&stack, (int)c);

        if(c == '*')
            stack_ll_push(&stack, (int)c);

        while(c >= '0' && c <= '9'){
            vector_push(vector, &c);
            scanf("%1c", &c);
        }

        if(c != '('){
            elem = ' ';
            vector_push(vector, &elem);
        }
            
    }

    while(!stack_ll_is_empty(&stack)){
        elem = (char)stack_ll_pop(&stack);
        vector_push(vector, &elem);
    }

    return *vector;
}

/* ******************************************************************************** */

int evaluate(struct vector *vector){
    char *c;
    int x;
    int sum = 0;

    struct stack_ll stack = stack_ll_init();

    for(int i = 0; i < vector->length; i++){
        c = (char*)vector_get(vector, i);

        if(*c == ' ')
            continue;

        x = 0;

        if(*c == '+')
            x = stack_ll_pop(&stack) + stack_ll_pop(&stack); 

        if(*c == '*')
            x = stack_ll_pop(&stack) * stack_ll_pop(&stack);

        while(*c >= '0' && *c <= '9'){
            x = 10*x + (*c - '0');
            i++;
            c = (char*)vector_get(vector, i);
        }
        stack_ll_push(&stack, x);
    }

    return x;
}

/* ******************************************************************************** */