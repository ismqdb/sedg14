/* ******************************************************************************** */

#include <stdio.h>

/* ******************************************************************************** */

#include "Snippets/12. stack/12. stackArray.h"

/* ******************************************************************************** */

struct stackArray stack;

enum {noOfElems = 8};

/* ******************************************************************************** */

void* producer(void *){
    for(int i = 0; i < noOfElems; i++){
        int x = i*3;
        stackArrayPush(&stack, &x);
    }
}

/* ******************************************************************************** */

void* consumer(void *){
    for(int i = 0; i < noOfElems; i++){
        int x;
        stackArrayPop(&stack, &x);
        printf("%d\n", x);
    }
}

/* ******************************************************************************** */

int main(){
    stackArrayInit(&stack, sizeof(int), 16);

    pthread_t prod;
    pthread_t cons;

    pthread_create(&cons, NULL, consumer, NULL);
    pthread_create(&prod, NULL, producer, NULL);

    pthread_join(cons, NULL);
    pthread_join(prod, NULL);
}

/* ******************************************************************************** */