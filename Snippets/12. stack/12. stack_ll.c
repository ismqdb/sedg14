/* ******************************************************************************** */

#include "./12. stack_ll.h"

/* ******************************************************************************** */

struct stack_ll stack_ll_init(){
    struct stack_ll stack;
    
    stack.head = node_alloc();
    stack.tail = node_alloc();

    stack.head->next = stack.tail;
    stack.head->key = 0;
    stack.tail->next = stack.tail;

    return stack;
}

/* ******************************************************************************** */

void stack_ll_push(struct stack_ll *stack, int v){
    struct node *t = node_alloc();
    t->key = v;
    t->next = stack->head->next;
    stack->head->next = t; 
}

/* ******************************************************************************** */

int stack_ll_pop(struct stack_ll *stack){
    int x;
    struct node *t = stack->head->next;
    stack->head->next = t->next;
    x = t->key;
    free(t);
    return x;
}

/* ******************************************************************************** */

int stack_ll_is_empty(struct stack_ll *stack){
    return stack->head->next == stack->tail;
}

/* ******************************************************************************** */