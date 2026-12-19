/* ******************************************************************************** */

#ifndef VEC4_H
#define VEC4_H

/* ******************************************************************************** */

#include <assert.h>
#include <math.h>

/* ******************************************************************************** */

struct vec4 create_vec4(float, float, float, float);

/* ******************************************************************************** */

struct vec4 add_vec(struct vec4, struct vec4);
struct vec4 sub_vec(struct vec4, struct vec4);

/* ******************************************************************************** */

float magnitude(struct vec4);
struct vec4 normalize(struct vec4);
struct vec4 scalar_mul(struct vec4, int);

/* ******************************************************************************** */

struct vec4 component_product(struct vec4, struct vec4);
float dot_product(struct vec4, struct vec4);
struct vec4 cross_product(struct vec4, struct vec4);

/* ******************************************************************************** */

struct vec4 {
    float x;
    float y;
    float z;
    float w;
};

/* ******************************************************************************** */

#endif /* VEC4_H */

/* ******************************************************************************** */