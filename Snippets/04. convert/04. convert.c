/* ******************************************************************************** */

#include "./04. convert.h"

/* ******************************************************************************** */

int convert(){
    char c;
    unsigned long value = 0;
    int pow = 1;

    int chunk = 5;
    int current_size = 0;

    char* ptr = (char*)malloc(chunk);
    current_size = chunk;
    int i;

    for(i = 0; i < current_size; i++){
        if(i == (current_size-1)){
            ptr = (char*)realloc(ptr, current_size+chunk);
            current_size += chunk;
        }

        scanf("%1c", &c);
        if(!isdigit(c) || c == ' ')
            break;
        ptr[i] = c;
    }

    if(i > 9){
        fprintf(stderr, "Overflow. Use 9 digits or less.\n");
        errno = EIO;
        return 0;
    }

    while(i-- > 0){
        value += (pow * (ptr[i] - '0'));
        pow *= 10;
    }

    return value;
}

/* ******************************************************************************** */