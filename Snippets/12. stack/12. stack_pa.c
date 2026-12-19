/* ******************************************************************************** */

#include "./12. stack_pa.h"

/* ******************************************************************************** */

struct stack_pa stack_pa_init(int size){
    struct stack_pa stack;

    stack.key_array = malloc(size*sizeof(struct node*));
    stack.next = (int*)malloc(size*sizeof(int));

    stack.head = 0;
    stack.tail = 1;
    stack.current = 2;

    stack.next[stack.head] = stack.tail;
    stack.next[stack.tail] = stack.tail;

    return stack;
}

/* ******************************************************************************** */

void stack_pa_push(struct stack_pa *stack, int v){
    struct node *new = node_alloc_int(v);
    stack->key_array[stack->current] = new;

    stack->next[stack->current] = stack->next[stack->head];
    stack->next[stack->head] = stack->current;

    stack->current++;
}

/* ******************************************************************************** */

int stack_pa_is_empty(struct stack_pa *stack){
    return stack->current == 2;
}

/* ******************************************************************************** */

struct node* stack_pa_pop(struct stack_pa *stack){
    if(stack_pa_is_empty(stack))
        return NULL;

    struct node *ret = stack->key_array[stack->next[stack->head]];

    stack->current = stack->next[stack->head];
    stack->next[stack->head] = stack->next[stack->current];
    stack->next[stack->current] = 0;

    return ret;
}

/* ******************************************************************************** */

void stack_pa_deinit(struct stack_pa *stack){
    stack->next[stack->head] = 0;
    stack->next[stack->tail] = 0;

    stack->head = 0;
    stack->tail = 0;
    stack->current = 0;

    free(stack->key_array);
}

/* ******************************************************************************** */