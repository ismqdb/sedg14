/* ******************************************************************************** */

#include "vec4.h"

/* ******************************************************************************** */

struct vec4 create_vec4(float _x, float _y, float _z, float _w){
    struct vec4 vec;

    vec.x = _x;
    vec.y = _y;
    vec.z = _z;
    vec.w = _w;

    return vec;
}

/* ******************************************************************************** */

struct vec4 add_vec(struct vec4 a, struct vec4 b){
    assert(a.w == b.w);

    struct vec4 result;

    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;

    return result;
}

/* ******************************************************************************** */

struct vec4 sub_vec(struct vec4 a, struct vec4 b){
    assert(a.w == b.w);

    struct vec4 result;

    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;

    return result;
}

/* ******************************************************************************** */

float magnitude(struct vec4 vec){
    float sum = 0;

    sum += vec.x*vec.x;
    sum += vec.y*vec.y;
    sum += vec.z*vec.z;

    return sum;
}

/* ******************************************************************************** */

struct vec4 normalize(struct vec4 vec){
    struct vec4 result;
    float _mag = magnitude(vec);

    result.x = vec.x/_mag;
    result.y = vec.y/_mag;
    result.z = vec.z/_mag;

    result.w = vec.w;

    return result;
}

/* ******************************************************************************** */

struct vec4 scalar_mul(struct vec4 vec, int mul){
    assert(mul != 0);

    struct vec4 result;

    result.x = vec.x*mul;
    result.y = vec.y*mul;
    result.z = vec.z*mul;

    result.w = vec.w;

    return result;
}

/* ******************************************************************************** */

struct vec4 component_product(struct vec4 a, struct vec4 b){
    assert(a.w == b.w);

    struct vec4 result;

    result.x = a.x * b.x;
    result.y = a.y * b.y;
    result.z = a.z * b.z;
    result.w = a.w;

    return result;
}

/* ******************************************************************************** */

float dot_product(struct vec4 a, struct vec4 b){
    struct vec4 result;

    result.x = a.x * b.x;
    result.y = a.y * b.y;
    result.z = a.z * b.z;

    return result.x + result.y + result.z;
}

/* ******************************************************************************** */

struct vec4 cross_product(struct vec4 a, struct vec4 b){
    struct vec4 result;

    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * a.x;

    result.w = 0.0;

    return result;
}

/* ******************************************************************************** */