/* ******************************************************************************** */

#include "./19. fibonacci.h"

/* ******************************************************************************** */


int fibonacci_iterative(int n){
    int i;
    int *array = (int*)malloc((n+2)*sizeof(int));
    array[0] = array[1] = 1;

    for(i = 2; i <= n; i++)
        array[i] = array[i-1] + array[i-2];
        
    return array[n];
}

/* ******************************************************************************** */

int fibonacci_recursive(int n){
    if(n < 0)
        return -1;

    if(n <= 1)
        return 1;
    
    return fibonacci_recursive(n-1) + fibonacci_recursive(n-2);
}

/* ******************************************************************************** */

int fibonacci_rr1(int n){
    if(n < 0)
        return -1;

    if(n <= 1)
        return 1;
    
    struct stack_array stack;
    stack_array_init(&stack, sizeof(int), 16);

    for(int i = n; i >= 2; i--)
        stack_array_push(&stack, &i);

    int x = 1;
    stack_array_push(&stack, &x);

    while(stack_array_size(&stack) > 1){
        int n1;
        int n2; 
        
        stack_array_pop(&stack, &n1);
        stack_array_pop(&stack, &n2);

        int n3 = n1+n2;

        stack_array_push(&stack, &n3);
    }  

    int result;
    stack_array_pop(&stack, &result);

    return result;
}

/* ******************************************************************************** */

int fibonacci_rr2(int n){
    if(n < 0)
        return -1;

    if(n <= 1)
        return 1;
    
    struct stack_array stack;
    stack_array_init(&stack, sizeof(int), 16);

    int *array = (int*)malloc((n+2)*sizeof(int));

    for(int i = n; i >= 2; i--)
        stack_array_push(&stack, &i);

    int x = 1;
    stack_array_push(&stack, &x);

    array[0] = 1;

    for(int i = 2; !stack_array_is_empty(&stack); i++){
        int n1;
        stack_array_pop(&stack, &n1);

        array[i] = n1+array[i-1];
    }  

    return array[n]; 
}

/* ******************************************************************************** */

int fibonacci_rr3(){
    
}

/* ******************************************************************************** */