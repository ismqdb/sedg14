/* ******************************************************************************** */

#include "23. shellSort.h"

/* ******************************************************************************** */

void shellSort(int array[], int size){
    int i;
    int j;
    int h;
    int temp;

    for(h = 1; h <= size/9; h = 3*h+1)
        ;

    for(; h > 0; h /= 3){
        for(i = h; i < size; i++)
        {
            temp = array[i];
            j = i;

            while(j>=h && array[j-h]>temp)
            {
                array[j] = array[j-h];
                j -= h;
            }
            array[j] = temp;
        }
    }
}

/* ******************************************************************************** */