/* ******************************************************************************** */

#include "./18. tree_traversal.h"

/* ******************************************************************************** */

void levelOrder(struct treeNode* t){
    struct queueArray queue;

    if (!queueArrayInit(&queue, sizeof(struct treeNode*), 50))
        return;

    if (t != NULL)
        queueArrayPut(&queue, &t);

    while (!queueArrayIsEmpty(&queue)) {
        queueArrayGet(&queue, &t);

        visitTreeNode(t);

        if (t->left != NULL)
            queueArrayPut(&queue, &t->left);

        if (t->right != NULL)
            queueArrayPut(&queue, &t->right);
    }

    queueArrayDeinit(&queue);
}

/* ******************************************************************************** */

void preOrder(struct treeNode *t){
    struct stackArray stack;
    stackArrayInit(&stack, sizeof(int), 16);

    stackArrayPush(&stack, t);

    while(!stackArrayIsEmpty(&stack)){
        stackArrayPop(&stack, t);

        visitTreeNode(t);

        if(t->right != NULL)
            stackArrayPush(&stack, t->right);

        if(t->left != NULL)
            stackArrayPush(&stack, t->left);
    }

    stackArrayDeinit(&stack);
}

/* ******************************************************************************** */

void inOrder(struct treeNode *t){
    struct stackArray stack;
    stackArrayInit(&stack, sizeof(int), 16);
    struct treeNode *temp;
    
    do {
        if(t->left != NULL){
            temp = t->left;
            t->left = NULL;
            stackArrayPush(&stack, t);
            t = temp;
        } else {
            visitTreeNode(t);
            stackArrayPop(&stack, t);
            
            if(t->right != NULL){
                stackArrayPush(&stack, t->right);
                t->right = NULL;
            }
        }
    } while(!stackArrayIsEmpty(&stack));

    visitTreeNode(t);
    stackArrayDeinit(&stack);
}

/* ******************************************************************************** */

void postOrder(struct treeNode *t){
    struct stackArray stack;
    stackArrayInit(&stack, sizeof(int), 16);
    struct treeNode *temp;

    do {
        if(t->left != NULL && t->right != NULL){
            temp = t->right;
            t->right = NULL;
            stackArrayPush(&stack, t);
            stackArrayPush(&stack, temp);
            t = t->left;
        } else {
            visitTreeNode(t);
            stackArrayPop(&stack, t);
        }
    } while(!stackArrayIsEmpty(&stack));

    visitTreeNode(t);

    stackArrayDeinit(&stack);
}

/* ******************************************************************************** */

void preOrderIterative(struct treeNode *t){
    struct stackArray stack;
    stackArrayInit(&stack, sizeof(int), 16);

    stackArrayPush(&stack, t);

    while(!stackArrayIsEmpty(&stack)){
        stackArrayPop(&stack, t);

        while(t != NULL){
            visitTreeNode(t);
            stackArrayPush(&stack, t->right);
            t = t->left;
        }
    }
}

/* ******************************************************************************** */

void preOrderRecursive(struct treeNode *t){
    if(t != NULL){
        visitTreeNode(t);
        preOrderRecursive(t->left);
        preOrderRecursive(t->right);
    }
}

/* ******************************************************************************** */

void inOrderRecursive(struct treeNode *t){
    if(t != NULL){
        inOrderRecursive(t->left);
        visitTreeNode(t);
        inOrderRecursive(t->right);
    }
}

/* ******************************************************************************** */