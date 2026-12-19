/* ******************************************************************************** */

#include "./09. list_dl.h"

/* ******************************************************************************** */

struct list_dl list_dl_init(){
    struct list_dl list;

    list.head = node_dll_alloc();
    list.tail = node_dll_alloc();

    list.head->prev = list.head;
    list.head->next = list.tail;

    list.tail->prev = list.head;
    list.tail->next = list.tail;
}

/* ******************************************************************************** */

void list_dl_deinit(struct list_dl *list){
    free(list->head);
    free(list->tail);
}

/* ******************************************************************************** */

struct node_dll* list_dl_insert_after(struct node_dll *node, int value){
    struct node_dll *new = node_dll_alloc();
    new->key = value;

    new->next = node->next;
    node->next = new;
    new->prev = node;

    return new;
}

/* ******************************************************************************** */

void list_dl_remove_next(struct node_dll *node){
    node->next = node->next->next;
    node->next->prev = node;
}

/* ******************************************************************************** */