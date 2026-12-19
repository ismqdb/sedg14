/* ******************************************************************************** */

#include <stdio.h>

/* ******************************************************************************** */

#include "Snippets/12. stack/12. stackArray.h"

/* ******************************************************************************** */

struct stackArray stack;

enum {noOfElems = 8};

/* ******************************************************************************** */

void* producer(void *){
    for(int i = 0; i < noOfElems; i++)
        stackArrayPushInt(&stack, i*3);
}

/* ******************************************************************************** */

void* consumer(void *){
    for(int i = 0; i < noOfElems; i++){
        int x = stackArrayPopInt(&stack);
        printf("%d\n", x);
    }
}

/* ******************************************************************************** */

int main(){
    stack = stackArrayInit(STACK_TYPE_INT, 16);

    pthread_t prod;
    pthread_t cons;

    pthread_create(&cons, NULL, consumer, NULL);
    pthread_create(&prod, NULL, producer, NULL);

    pthread_join(cons, NULL);
    pthread_join(prod, NULL);
}

/* ******************************************************************************** */