/* ******************************************************************************** */

#include "./node.h"

/* ******************************************************************************** */

struct node* node_alloc(){
    return (struct node*)malloc(sizeof(struct node*));
}

/* ******************************************************************************** */

struct node* node_alloc_int(int value){
    struct node *n = (struct node*)malloc(sizeof(struct node*));
    n->key = value;
    return n;
}

/* ******************************************************************************** */

void node_dealloc(struct node *node){
    if(node != NULL)
        free(node);
}

/* ******************************************************************************** */