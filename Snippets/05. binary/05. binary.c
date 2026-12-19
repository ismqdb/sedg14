/* ******************************************************************************** */

#include "./05. binary.h"

/* ******************************************************************************** */

int binary(int num){
    int *ptr = (int*)malloc(sizeof(int));
    int current_size = 1;
    for(int i = 0; num>0; i++){
        *(ptr+i) = num%2;
        num/=2;
        current_size++;
        ptr = (int*)realloc(ptr, current_size*sizeof(int));
    }
    current_size--;

    while(current_size-->0)
        printf("%d", *(ptr+current_size));
        
    free(ptr);
    putchar(10);
}

/* ******************************************************************************** */