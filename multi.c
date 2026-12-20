/* ******************************************************************************** */

#include <stdio.h>
#include <pthread.h>

/* ******************************************************************************** */

#include "Snippets/12. stack/12. stack_array.h"

/* ******************************************************************************** */

struct stack_array stack;
struct container *container;

enum {no_of_elems = 8};

/* ******************************************************************************** */

void* producer(void *){
    for(int i = 0; i < no_of_elems; i++){
        int x = i*3;
        container_put(container, &x);
    }
}

/* ******************************************************************************** */

void* consumer(void *){
    int i = 0;
    
    while(i < no_of_elems){
        int x;
        int popped = container_get(container, &x);

        if(popped){
            printf("%d\n", x);
            i++;
        }
    }
}

/* ******************************************************************************** */

int main(){
    stack_array_init(&stack, sizeof(int), 16);
    container = &stack.base;

    pthread_t prod;
    pthread_t cons;

    pthread_create(&cons, NULL, consumer, NULL);
    pthread_create(&prod, NULL, producer, NULL);

    pthread_join(cons, NULL);
    pthread_join(prod, NULL);
}

/* ******************************************************************************** */