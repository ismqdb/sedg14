/* ******************************************************************************** */

#include "q_sort.h"

/* ******************************************************************************** */

int partition(int array[], int left, int right){
    int i;
    int pivot;
    int j;
    int temp;

    if (right > left) {
        pivot = array[right];
        i = left - 1;
        j = right;

        while (1) {
            while (array[++i] < pivot)
                ;

            while (array[--j] > pivot)
                ;

            if (i >= j) break;

            temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }

        temp = array[i];
        array[i] = array[right];
        array[right] = temp;
    }

    return i;
}

/* ******************************************************************************** */

void q_sort(int array[], int left, int right){
    int i;

    if(right > left){
        i = partition(array, left, right);
        q_sort(array, left, i-1);
        q_sort(array, i+1, right);
    }
}

/* ******************************************************************************** */