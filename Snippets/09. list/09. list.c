/* ******************************************************************************** */

#include "./09. list.h"

/* ******************************************************************************** */

struct list list_init(){
    struct list list;

    list.head = node_alloc();
    list.tail = node_alloc();

    list.head->next = list.tail;
    list.tail->next = list.tail;

    return list;
}

/* ******************************************************************************** */

void list_delete_next(struct node *t){
    struct node *x = t->next;
    t->next = t->next->next;
    node_dealloc(x);
}

/* ******************************************************************************** */

struct node* list_insert_after(int v, struct node *t){
    if(t == NULL)
        return NULL;

    struct node *x = node_alloc();
    x->key = v;
    x->next = t->next;
    t->next = x;
    return x;
}

/* ******************************************************************************** */

struct node* list_move_next_to_front(struct list *list, struct node *t){
    struct node *temp = t->next;
    t->next = t->next->next;
    
    temp->next = list->head->next;
    list->head->next = temp;
    return temp;
}

/* ******************************************************************************** */

void list_exchange(struct node *t, struct node *u){
    struct node *temp = t->next;
    
    t->next = t->next->next;
    temp->next = u->next->next;
    
    u->next->next = t->next;
    t->next = u->next;

    u->next = temp;
}

/* ******************************************************************************** */