/* ******************************************************************************** */

#pragma once

/* ******************************************************************************** */

#include <assert.h>
#include <math.h>

/* ******************************************************************************** */

struct vec4 createVec4(float, float, float, float);

/* ******************************************************************************** */

struct vec4 addVec(struct vec4, struct vec4);
struct vec4 subVec(struct vec4, struct vec4);

/* ******************************************************************************** */

float magnitude(struct vec4);
struct vec4 normalize(struct vec4);
struct vec4 scalarMul(struct vec4, int);

/* ******************************************************************************** */

struct vec4 componentProduct(struct vec4, struct vec4);
float dotProduct(struct vec4, struct vec4);
struct vec4 crossProduct(struct vec4, struct vec4);

/* ******************************************************************************** */

struct vec4 {
    float x;
    float y;
    float z;
    float w;
};

/* ******************************************************************************** */