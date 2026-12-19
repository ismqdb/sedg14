/* ******************************************************************************** */

#include "./01. gcd.h"

/* ******************************************************************************** */

void swap(unsigned long *x, unsigned long *y){
    unsigned long z;

    z = *x;
    *x = *y;
    *y = z;
}

/* ******************************************************************************** */

unsigned long gcd(unsigned long u, unsigned long v){
    unsigned long t;

    u = abs(u);
    v = abs(v);

    while(u > 0){
        if(u < v)
            swap(&u, &v);
        u = u-v;
    }
    return v;
}

/* ******************************************************************************** */

unsigned long gcdRecursive(unsigned long *u, unsigned long *v){
    unsigned long t;

    *u = abs(*u);
    *v = abs(*v);

    if(*u > 0){
        if(*u < *v)
            swap(u, v);
        *u %= *v;
        gcdRecursive(u, v);
    }
    return *v;
}

/* ******************************************************************************** */

unsigned long gcdMod(unsigned long u, unsigned long v){
    unsigned long t;

    //u = abs(u);
    //v = abs(v);

    while(u>0){
        if(u<v)
            swap(&u, &v);
        printf("%lu %lu\n", u, v);
        u %= v;
    }
    printf("%lu %lu\n", u, v);
    return v;
}

/* ******************************************************************************** */

unsigned long gcd3(unsigned long x, unsigned long y, unsigned long z){
    return gcdMod(gcdMod(x,y), z);
}

/* ******************************************************************************** */