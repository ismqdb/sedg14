/* ******************************************************************************** */

#include <stdio.h>

/* ******************************************************************************** */

#include "Snippets/12. stack/12. stack_array.h"

/* ******************************************************************************** */

struct stack_array stack;

enum {no_of_elems = 8};

/* ******************************************************************************** */

void* producer(void *){
    for(int i = 0; i < no_of_elems; i++){
        int x = i*3;
        stack_array_push(&stack, &x);
    }
}

/* ******************************************************************************** */

void* consumer(void *){
    for(int i = 0; i < no_of_elems; i++){
        int x;
        stack_array_pop(&stack, &x);
        printf("%d\n", x);
    }
}

/* ******************************************************************************** */

int main(){
    stack_array_init(&stack, sizeof(int), 16);

    pthread_t prod;
    pthread_t cons;

    pthread_create(&cons, NULL, consumer, NULL);
    pthread_create(&prod, NULL, producer, NULL);

    pthread_join(cons, NULL);
    pthread_join(prod, NULL);
}

/* ******************************************************************************** */