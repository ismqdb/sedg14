/* ******************************************************************************** */

#include "point.h"

/* ******************************************************************************** */

struct point make_point(int x, int y){
    assert(x >= 0);
    assert(y >= 0);

    struct point p = {.x = x, .y = y};
    return p;
}

/* ******************************************************************************** */

int is_same_point(struct point *pt1, struct point *pt2){
    return pt1->x == pt2->x && pt1->y == pt2->y;
}

/* ******************************************************************************** */

struct point *middle_point(struct point *pt1, struct point *pt2){
    struct point *pt = (struct point*)malloc(sizeof(struct point));
    pt->x = (pt1->x+pt2->x)/2;
    pt->y = (pt1->y+pt2->y)/2;
    return pt;
}

/* ******************************************************************************** */

void draw_point(struct point *pt){
    
}

/* ******************************************************************************** */

void line_segment(struct point *pt1, struct point *pt2){
    if(!is_same_point(pt1, pt2)){
        struct point *m = middle_point(pt1, pt2);
        draw_point(m);
        line_segment(pt1, m);
        line_segment(m, pt2);
    }
}

/* ******************************************************************************** */