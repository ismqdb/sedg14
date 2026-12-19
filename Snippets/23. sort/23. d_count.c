/* ******************************************************************************** */

#include "23. d_count.h"

/* ******************************************************************************** */

#include <stdio.h>
#include <stdlib.h>

/* ******************************************************************************** */

void simpledc(int size){
    int *array = (int*)malloc(size * sizeof(int));
    int *idx = (int*)malloc(size * sizeof(int));

    for(int i = 0; i < size; i++){
        array[i] = i;
        idx[i] = (size-1)-i;
    }

    for(int i = 0; i < size-1; i++)
        idx[array[i]] = array[i];

    for(int i = 0; i < size-1; i++)
        printf("%d ", array[idx[i]]);
}

/* ******************************************************************************** */

// no_of_elems records
// keys: [0, max_key-1]

void distr_count(int *in, int no_of_elems, int max_key){
    int *count = (int*)malloc(max_key * sizeof(int));
    int *out = (int*)malloc(no_of_elems * sizeof(int));

    memset(count, 0, max_key*sizeof(int));
    memset(out, 0, no_of_elems*sizeof(int));

    for(int i = 0; i < no_of_elems; i++)
        count[in[i]]++;

    for(int j = 0; j < max_key; j++)
        count[j] = count[j-1] + count[j];

    for(int i = no_of_elems-1; i > -1; i--){
        out[count[in[i]]-1] = in[i];
        count[in[i]]--;
    }
    
    for(int i = 0; i < no_of_elems; i++)
        in[i] = out[i];
}

/* ******************************************************************************** */