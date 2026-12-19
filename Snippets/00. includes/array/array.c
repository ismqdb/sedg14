/* ******************************************************************************** */

#include "./array.h"

/* ******************************************************************************** */

struct array createArray(enum arrayType t){
    assert(t > ARRAY_TYPE_MIN && t < ARRAY_TYPE_MAX);

    struct array array;

    array.type = t;
    array.size = 0;
    array.capacity = 16;

    switch(array.type){
        case ARRAY_TYPE_INT:
            array.elems.i = heapAllocSized(int, array.capacity);
            array.elems.i[0] = '\0';
            break;

        case ARRAY_TYPE_FLOAT:
            array.elems.f = heapAllocSized(float, array.capacity);
            array.elems.f[0] = '\0';
            break;
    }

    return array;
}

/* ******************************************************************************** */

struct array arrayFromRaw_int(enum arrayType t, int *elems, int size){
    assert(t > ARRAY_TYPE_MIN && t < ARRAY_TYPE_MAX);

    struct array array = createArray(t);

    while(array.capacity < size)
        arrayReserve(&array);

    memcpy(array.elems.i, elems, size*sizeof(int));
    array.size = size;

    return array;
}

/* ******************************************************************************** */

struct array arrayFromRaw_float(enum arrayType t, float *elems, int size){
    assert(t > ARRAY_TYPE_MIN && t < ARRAY_TYPE_MAX);

    struct array array = createArray(t);

    while(array.capacity < size)
        arrayReserve(&array);

    memcpy(array.elems.f, elems, size*sizeof(float));
    array.size = size;

    return array;
}

/* ******************************************************************************** */

void arrayDestroy(struct array *array){
    array->size = 0;

    switch(array->type){
        case ARRAY_TYPE_INT:
            free(array->elems.i);
            break;

        case ARRAY_TYPE_FLOAT:
            free(array->elems.f);
            break;
    }
}

/* ******************************************************************************** */

void arrayReserve(struct array *array){
    array->capacity *= 2;

    switch(array->type){
        case ARRAY_TYPE_INT:
            array->elems.i = 
                heapRealloc(int, array->elems.i, array->capacity);
            break;

        case ARRAY_TYPE_FLOAT:
            array->elems.f = 
                heapRealloc(float, array->elems.f, array->capacity);
            break;
    }
}

/* ******************************************************************************** */

void* arrayGetBytes(struct array *array){
    switch(array->type){
        case ARRAY_TYPE_INT:
            return (void*)array->elems.i;

        case ARRAY_TYPE_FLOAT:
            return (void*)array->elems.f;
    }
}

/* ******************************************************************************** */

int arrayByteSize(struct array *array){
    switch(array->type){
        case ARRAY_TYPE_INT:
            return sizeof(int) * array->size;

        case ARRAY_TYPE_FLOAT:
            return sizeof(float) * array->size;
    }
}

/* ******************************************************************************** */

void arrayInsert_int(struct array *array, int value){
    if(array->size == array->capacity)
        arrayReserve(array);

    array->elems.i[array->size] = value;
    array->size++;
}

/* ******************************************************************************** */

void arrayInsert_float(struct array *array, float value){
    if(array->size == array->capacity)
        arrayReserve(array);

    array->elems.f[array->size] = value;
    array->size++;
}

/* ******************************************************************************** */

void arrayFill_int(struct array *array, int *ptr, int size){
    assert(array->type > ARRAY_TYPE_MIN && array->type < ARRAY_TYPE_MAX);
    memset(array->elems.i, *ptr, size*sizeof(int));
}

/* ******************************************************************************** */

void arrayFill_float(struct array *array, float *ptr, int size){
    assert(array->type > ARRAY_TYPE_MIN && array->type < ARRAY_TYPE_MAX);
    memset(array->elems.f, *ptr, size*sizeof(float));
}

/* ******************************************************************************** */

struct array arrayMove(struct array *src){
    struct array dest = createArray(src->type);

    while(dest.capacity < src->size)
        arrayReserve(&dest);

    switch(src->type){
        case ARRAY_TYPE_INT:
            dest = arrayFromRaw_int(src->type, src->elems.i, src->size);
            break;

        case ARRAY_TYPE_FLOAT:
            dest = arrayFromRaw_float(src->type, src->elems.f, src->size);
            break;
    }
    dest.size = src->size;

    arrayDestroy(src);

    return dest;
}

/* ******************************************************************************** */

struct array arrayCopy(struct array *src){
    struct array dest = createArray(src->type);

    while(dest.capacity < src->size)
        arrayReserve(&dest);

    switch(src->type){
        case ARRAY_TYPE_INT:
            dest = arrayFromRaw_int(src->type, src->elems.i, src->size);
            break;

        case ARRAY_TYPE_FLOAT:
            dest = arrayFromRaw_float(src->type, src->elems.f, src->size);
            break;
    }
    dest.size = src->size;

    return dest;
}

/* ******************************************************************************** */

struct array arrayAppend(struct array *dest, struct array *src){
    assert(dest->type == src->type);

    while(dest->capacity < (dest->size+src->size))
        arrayReserve(dest);

    switch(src->type){
        case ARRAY_TYPE_INT:
            memcpy(&dest->elems.i[dest->size], src->elems.i, src->size*sizeof(int));
            break;

        case ARRAY_TYPE_FLOAT:
            memcpy(&dest->elems.f[dest->size], src->elems.f, src->size*sizeof(float));
            break;
    }
    dest->size += src->size;    
}

/* ******************************************************************************** */

void arrayPrint(struct array *array){
    switch(array->type){
        case ARRAY_TYPE_INT:
            for(int i = 0; i < array->size; i++)
                printf("%f ", array->elems.i[i]);
            break;

        case ARRAY_TYPE_FLOAT:
            for(int i = 0; i < array->size; i++)
                printf("%0.2f ", array->elems.f[i]);
            break;
    }
    putchar(10);
}

/* ******************************************************************************** */

void arrayInsert_vec4(struct array *array, struct vec4 vec){
    arrayInsert_float(array, vec.x);
    arrayInsert_float(array, vec.y);
    arrayInsert_float(array, vec.z);
    arrayInsert_float(array, vec.w);
}

/* ******************************************************************************** */