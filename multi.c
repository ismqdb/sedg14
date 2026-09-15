/* ******************************************************************************** */

#include <stdio.h>

/* ******************************************************************************** */

#include "Snippets/12. stack/12. stackArray.h"

/* ******************************************************************************** */

struct stackArray stack;

enum {noOfElems = 8};

/* ******************************************************************************** */

none* producer(void *){
    for(int i = 0; i < noOfElems; i++)
        stackArrayPushInt(&stack, i*3);
}

/* ******************************************************************************** */

none* consumer(void *){
    for(int i = 0; i < noOfElems; i++){
        i32 x = stackArrayPopInt(&stack);
        printf("%d\n", x);
    }
}

/* ******************************************************************************** */

i32 main(){
    stack = stackArrayInit(STACK_TYPE_INT, 16);

    pthread_t prod;
    pthread_t cons;

    pthread_create(&cons, NULL, consumer, NULL);
    pthread_create(&prod, NULL, producer, NULL);

    pthread_join(cons, NULL);
    pthread_join(prod, NULL);
}

/* ******************************************************************************** */