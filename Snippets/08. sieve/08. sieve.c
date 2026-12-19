/* ******************************************************************************** */

#include "./08. sieve.h"

/* ******************************************************************************** */

int sieve(int size){
    assert(size >= 2);

    int i,j;
    
    int* a = (int*)malloc(size*sizeof(int));

    for(a[1]=0, i=2; i<size; i++)
        a[i]=1;

    for(i=2; i <= size/2; i++)
        for(j=2; j <= size/i; j++)
            if((i*j)<size)
                a[i*j] = 0;

    for(i = 1; i < size; i++)
        if(a[i]){
            int result = a[i];
            free(a);
            return result;
        }
}

/* ******************************************************************************** */

int sieve_unbounded(){
    unsigned long i;
    unsigned long j;

    size_t size = 30000000;

    int *vec = (int*)malloc(((int)pow(10, 9)) * sizeof(int));

    for(vec[1] = 0, i = 2; i < size; i++)
        vec[i] = 1;

    for(i = 2; i <= size / 2; i++)
        for(j = 2; j <= size / i; j++)
            if((i * j) < size)
                vec[i * j] = 0;

    int biggest_idx = 0;

    for(i = 1; i < size; i++)
        if(vec[i])
            biggest_idx = i;

    return biggest_idx;
}

/* ******************************************************************************** */

int sieve_optimized(){
    unsigned long i;
    unsigned long j;

    size_t n = 340000000;

    int *lp = (int*)malloc((n+1)*sizeof(int));
    int *pr = (int*)malloc((n+1)*sizeof(int));

    int pr_current = 0;

    for (int i=2; i <= n; ++i) {
        if (lp[i] == 0) {
            lp[i] = i;
            pr[pr_current++] = i;
        }

        for (int j = 0; i * pr[j] <= n; ++j) {
            lp[i * pr[j]] = pr[j];
            if (pr[j] == lp[i]) {
                break;
            }
        }
    }

    int biggest_idx = 0;

    for(i = 1; i < n; i++)
        if(lp[i])
            biggest_idx = i;

    return biggest_idx;
}

/* ******************************************************************************** */