/* ******************************************************************************** */

#include "./12. stack_ll.h"

/* ******************************************************************************** */

struct stackLL stackLLInit(){
    struct stackLL stack;
    
    stack.head = nodeAlloc();
    stack.tail = nodeAlloc();

    stack.head->next = stack.tail;
    stack.head->key = 0;
    stack.tail->next = stack.tail;

    return stack;
}

/* ******************************************************************************** */

void stackLLPush(struct stackLL *stack, int v){
    struct node *t = nodeAlloc();
    t->key = v;
    t->next = stack->head->next;
    stack->head->next = t; 
}

/* ******************************************************************************** */

int stackLLPop(struct stackLL *stack){
    int x;
    struct node *t = stack->head->next;
    stack->head->next = t->next;
    x = t->key;
    free(t);
    return x;
}

/* ******************************************************************************** */

int stackLLIsEmpty(struct stackLL *stack){
    return stack->head->next == stack->tail;
}

/* ******************************************************************************** */