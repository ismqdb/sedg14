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

// noOfElems records
// keys: [0, maxKey-1]

void distrCount(int *in, int noOfElems, int maxKey){
    int *count = (int*)malloc(maxKey * sizeof(int));
    int *out = (int*)malloc(noOfElems * sizeof(int));

    memset(count, 0, maxKey*sizeof(int));
    memset(out, 0, noOfElems*sizeof(int));

    for(int i = 0; i < noOfElems; i++)
        count[in[i]]++;

    for(int j = 0; j < maxKey; j++)
        count[j] = count[j-1] + count[j];

    for(int i = noOfElems-1; i > -1; i--){
        out[count[in[i]]-1] = in[i];
        count[in[i]]--;
    }
    
    for(int i = 0; i < noOfElems; i++)
        in[i] = out[i];
}

/* ******************************************************************************** */