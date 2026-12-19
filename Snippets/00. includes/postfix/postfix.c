/* ******************************************************************************** */

#include "./postfix.h"

/* ******************************************************************************** */

struct array getPostfix(){
    char c;
    struct stackLL stack = stackLLInit();

    struct array array = createArray(ARRAY_TYPE_INT);

    while(1){
        int readResult = scanf("%1c", &c);
        if(readResult == EOF || c == '\n')
            break;

        if(c == ')'){
            arrayInsert_int(&array, (char)stackLLPopInt(&stack));
        }

        if(c == '+')
            stackLLPushInt(&stack, (int)c);

        if(c == '*')
            stackLLPushInt(&stack, (int)c);

        while(c >= '0' && c <= '9'){
            arrayInsert_int(&array, c);
            scanf("%1c", &c);
        }

        if(c != '(')
            arrayInsert_int(&array, ' ');
            
    }

    while(!stackLLIsEmpty(&stack))
        arrayInsert_int(&array, (char)stackLLPopInt(&stack));

    return array;
}

/* ******************************************************************************** */

int evaluate(struct array *array){
    char c;
    int x;
    int sum = 0;

    struct stackLL stack = stackLLInit();
    for(int i = 0; i < array->size; i++){
        c = array->elems.i[i];

        if(c == ' ')
            continue;

        x = 0;

        if(c == '+')
            x = stackLLPopInt(&stack) + stackLLPopInt(&stack); 

        if(c == '*')
            x = stackLLPopInt(&stack) * stackLLPopInt(&stack);

        while(c>='0' && c<='9'){
            x = 10*x + (c-'0');
            i++;
            c = array->elems.i[i];
        }
        stackLLPushInt(&stack, x);
    }

    return x;
}

/* ******************************************************************************** */