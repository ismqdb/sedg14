/* ******************************************************************************** */

#include "./tree_node.h"

/* ******************************************************************************** */

struct tree_node* tree_node_init(){
    struct tree_node *n = (struct tree_node*)malloc(sizeof(struct tree_node));
    return n;
};

/* ******************************************************************************** */

struct tree_node* tree_node_init_char(char c){
    struct tree_node *n = (struct tree_node*)malloc(sizeof(struct tree_node));
    n->info = c;
    return n;
};

/* ******************************************************************************** */

void tree_node_deinit(struct tree_node *n){
    free(n);
}

/* ******************************************************************************** */

void visit_tree_node(struct tree_node *t){
    if(t == NULL)
        return;
    
    printf("%c ", t->info);
    fflush(stdout);
}

/* ******************************************************************************** */

int tnode_pair_compare(const void *t1, const void *t2){
    struct tnode_pair *d1 = *(struct tnode_pair**)t1;
    struct tnode_pair *d2 = *(struct tnode_pair**)t2;

    return d1->index > d2->index;
}

/* ******************************************************************************** */

int binary_tree_draw_recursive(
    struct tree_node* t, 
    struct tnode_pair **pairs, 
    int left, 
    int right
){
    static int current = 0;

    if(t == NULL)
        return -1;
    else {
        struct tnode_pair *x = (struct tnode_pair*)malloc(sizeof(struct tnode_pair));
        x->node = t;
        x->index = (left+right)/2;
        pairs[current++] = x;
    }

    if(t->left != NULL){
        int middle = (left+right)/2;
        binary_tree_draw_recursive(t->left, pairs, left, middle);
    }

    if(t->right != NULL){
        int middle = (left+right)/2;
        binary_tree_draw_recursive(t->right, pairs, middle, right);
    }

    return current;
}

/* ******************************************************************************** */

void external_path_len_tree_node(struct tree_node *t, int level, int *len){
    if(t->left || t->right)
        level++;

    if(t->left)
        external_path_len_tree_node(t->left, level, len);
    else
        len += level;

    if(t->right)
        external_path_len_tree_node(t->right, level, len);
    else
        len += level;
}

/* ******************************************************************************** */

int binary_tree_draw_recursive_driver(){
    int screen_width = 80;

    struct tree_node *t = build_parse_tree();
    
    struct tnode_pair **pairs = 
        (struct tnode_pair**)calloc(20, sizeof(struct tnode_pair**));

    int k = binary_tree_draw_recursive(t, pairs, 0, screen_width);

    qsort(pairs, k, sizeof(struct tnode_pair*), tnode_pair_compare);

    putchar(10);

    for(int pos = 0, printed = 0; pos < screen_width; pos++){
        if(pairs[printed] == NULL)
            continue;

        if(pairs[printed]->index == pos)
            printf("%c", pairs[printed++]->node->info);
        else
            putchar(' ');
    }

    putchar(10);
    putchar(10);

    return 1;
}

/* ******************************************************************************** */