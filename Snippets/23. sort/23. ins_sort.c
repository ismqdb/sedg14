/* ******************************************************************************** */

#include "23. ins_sort.h"

/* ******************************************************************************** */

void insertion_sort(int array[], int size){
    for(int i = 1; i < size; i++){
        int k = i;
        int temp = array[k];

        while(temp < array[k-1]){
            array[k] = array[k-1];
            k--;
        }
        array[k] = temp;
    }
}

/* ******************************************************************************** */

void insertion_sort_large_record(int array[], int indexes[], int size){
    int v;
    int j;

    for(int i = 0; i < size; i++)
        indexes[i] = i;

    for(int i = 0; i < size; i++){
        v = indexes[i];
        j = i;

        while(j > 0 && array[indexes[j-1]] > array[v]){
            indexes[j] = indexes[j-1];
            j--;
        }
        indexes[j] = v;
    }
}

/* ******************************************************************************** */

void insertion_sort_pointers(int array[], int *indexes[], int size){
    int *v;
    int j;

    for(int i = 0; i < size; i++)
        indexes[i] = &array[i];

    for(int i = 0; i < size; i++){
        v = indexes[i];
        j = i;

        while(*indexes[j-1] > *v){
            indexes[j] = indexes[j-1];
            j--;
        }
        indexes[j] = v;
    }
}

/* ******************************************************************************** */

void insitu(int array[], int indexes[], int size){
    int j;
    int k;
    int t;

    for(int i = 0; i < size; i++)
        if(indexes[i] != i){
            t = array[i];
            k = i;

            do {
                j = k;
                array[j] = array[indexes[j]];
                k = indexes[j];
                indexes[j] = j;
            } while (k != i);
            array[j] = t;
        }
}

/* ******************************************************************************** */