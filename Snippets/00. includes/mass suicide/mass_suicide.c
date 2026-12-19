/* ******************************************************************************** */

#include "./mass_suicide.h"

/* ******************************************************************************** */

int mass_suicide_array(int n, int m){
    if(n <= 0 || m <= 0)
        return -1;

    if(n<m)
        return -1;

    int *array = (int*)malloc(n*sizeof(int));

    int no_of_dead = 0;
    int current_count;

    for(int i = 0; i < n; i++)
        array[i] = 1;

    int i = 0;

    while(no_of_dead < (n-1)){
        current_count = 0;
        int idx;

        while(1){
            if(current_count == m){
                idx = i-1;
                break;
            }
            if(i == n)
                i = 0;
            if(array[i++] == 1)
                current_count++;
        }

        printf("%d ", idx);
        array[idx] = 0;
        no_of_dead++;
    }

    for(int i = 0; i < n; i++)
        if(array[i] == 1){
            free(array);
            putchar(10);
            return i;
        }
}

/* ******************************************************************************** */

void mass_suicide_linked_list(int n, int m){
    if(n <= 0 || m <= 0)
        return;

    if(n<m)
        return;

    int i;
    struct node *head;

    struct node *t = node_alloc();
    t->key = 0;
    head = t;

    for(i = 1; i < n; i++){
        t->next = node_alloc();
        t = t->next;
        t->key = i;
    }
    t->next = head;

    while(t != t->next){
        for(i = 0; i < (m-1); i++)
            t = t->next;
            
        printf("%d ", t->next->key);
        head = t->next;
        t->next = t->next->next;
        free(head);
    }

    putchar(10);
}

/* ******************************************************************************** */

void mass_suicide_recursive_driver(int n, int m){
    int i;
    struct node *head;

    struct node *t = node_alloc();
    t->key = 0;
    head = t;

    for(i = 1; i < n; i++){
        t->next = node_alloc();
        t = t->next;
        t->key = i;
    }
    t->next = head;

    mass_suicide_recursive(t, 5);    
    putchar(10);
}

/* ******************************************************************************** */

int mass_suicide_recursive(struct node *t, int m){
    if(t != t->next){
        struct node *head;

        for(int i = 0; i < (m-1); i++)
            t = t->next;
            
        printf("%d ", t->next->key);
        head = t->next;
        t->next = t->next->next;
        free(head);

        mass_suicide_recursive(t, m);
    }
}

/* ******************************************************************************** */