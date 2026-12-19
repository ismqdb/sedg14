/* ******************************************************************************** */

#include "./postfix.h"

/* ******************************************************************************** */

struct vector getPostfix(){
    char c;
    char elem;

    struct stackLL stack = stackLLInit();
    struct vector *vector = vector_new(sizeof(char));

    while(1){
        int readResult = scanf("%1c", &c);
        if(readResult == EOF || c == '\n')
            break;

        if(c == ')'){
            elem = (char)stackLLPop(&stack);
            vector_push(vector, &elem);           
        }

        if(c == '+')
            stackLLPush(&stack, (int)c);

        if(c == '*')
            stackLLPush(&stack, (int)c);

        while(c >= '0' && c <= '9'){
            vector_push(vector, &c);
            scanf("%1c", &c);
        }

        if(c != '('){
            elem = ' ';
            vector_push(vector, &elem);
        }
            
    }

    while(!stackLLIsEmpty(&stack)){
        elem = (char)stackLLPop(&stack);
        vector_push(vector, &elem);
    }

    return *vector;
}

/* ******************************************************************************** */

int evaluate(struct vector *vector){
    char *c;
    int x;
    int sum = 0;

    struct stackLL stack = stackLLInit();

    for(int i = 0; i < vector->length; i++){
        c = (char*)vector_get(vector, i);

        if(*c == ' ')
            continue;

        x = 0;

        if(*c == '+')
            x = stackLLPop(&stack) + stackLLPop(&stack); 

        if(*c == '*')
            x = stackLLPop(&stack) * stackLLPop(&stack);

        while(*c >= '0' && *c <= '9'){
            x = 10*x + (*c - '0');
            i++;
            c = (char*)vector_get(vector, i);
        }
        stackLLPush(&stack, x);
    }

    return x;
}

/* ******************************************************************************** */