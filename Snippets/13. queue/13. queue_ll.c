/* ******************************************************************************** */

#include "./13. queue_ll.h"

/* ******************************************************************************** */

struct queue_ll queue_ll_init(){
    struct queue_ll queue;
    queue.head = NULL;

    return queue;
}

/* ******************************************************************************** */

void queue_ll_put(struct queue_ll *queue, int value){
    struct node *item = node_alloc();
    struct node **p = &queue->head;

    if(queue->head == NULL){
        queue->head = item;
        return;
    }

    while((*p) != NULL)
        p = &(*p)->next;

    (*p) = item;
}

/* ******************************************************************************** */

struct node* queue_ll_get(struct queue_ll *queue){
    struct node *item = queue->head;

    queue->head = queue->head->next;
    return item;
}

/* ******************************************************************************** */

int queue_ll_is_empty(struct queue_ll *queue){
    return queue->head == NULL;
}

/* ******************************************************************************** */