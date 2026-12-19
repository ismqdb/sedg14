/* ******************************************************************************** */

#include "./19. fibonacci.h"

/* ******************************************************************************** */


int fibonacciIterative(int n){
    int i;
    int *array = (int*)malloc((n+2)*sizeof(int));
    array[0] = array[1] = 1;

    for(i = 2; i <= n; i++)
        array[i] = array[i-1] + array[i-2];
        
    return array[n];
}

/* ******************************************************************************** */

int fibonacciRecursive(int n){
    if(n < 0)
        return -1;

    if(n <= 1)
        return 1;
    
    return fibonacciRecursive(n-1) + fibonacciRecursive(n-2);
}

/* ******************************************************************************** */

int fibonacciRR1(int n){
    if(n < 0)
        return -1;

    if(n <= 1)
        return 1;
    
    struct stackArray stack;
    stackArrayInit(&stack, sizeof(int), 16);

    for(int i = n; i >= 2; i--)
        stackArrayPush(&stack, &i);

    int x = 1;
    stackArrayPush(&stack, &x);

    while(stackArraySize(&stack) > 1){
        int n1;
        int n2; 
        
        stackArrayPop(&stack, &n1);
        stackArrayPop(&stack, &n2);

        int n3 = n1+n2;

        stackArrayPush(&stack, &n3);
    }  

    int result;
    stackArrayPop(&stack, &result);

    return result;
}

/* ******************************************************************************** */

int fibonacciRR2(int n){
    if(n < 0)
        return -1;

    if(n <= 1)
        return 1;
    
    struct stackArray stack;
    stackArrayInit(&stack, sizeof(int), 16);

    int *array = (int*)malloc((n+2)*sizeof(int));

    for(int i = n; i >= 2; i--)
        stackArrayPush(&stack, &i);

    int x = 1;
    stackArrayPush(&stack, &x);

    array[0] = 1;

    for(int i = 2; !stackArrayIsEmpty(&stack); i++){
        int n1;
        stackArrayPop(&stack, &n1);

        array[i] = n1+array[i-1];
    }  

    return array[n]; 
}

/* ******************************************************************************** */

int fibonacciRR3(){
    
}

/* ******************************************************************************** */