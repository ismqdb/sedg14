
/* ******************************************************************************** */

#include "./22. recursionRemovalPreOrder.h"

/* ******************************************************************************** */

void preOrderRR0(struct treeNode* t)
{
    if (t != NULL) {
        visitTreeNode(t);
        preOrderRR0(t->left);
        preOrderRR0(t->right);
    }
}

/* ******************************************************************************** */

void preOrderRR1(struct treeNode* t)
{
    l:
        if (t == NULL)
            goto x;

        visitTreeNode(t);
        preOrderRR1(t->left);
        t = t->right;
        goto l;

    x:
        ;
}

/* ******************************************************************************** */

void preOrderRR2(struct treeNode* t)
{
    struct stackArray stack;

    if (!stackArrayInit(&stack, sizeof(struct treeNode*), 50))
        return;

    l:
        if (t == NULL)
            goto s;

        visitTreeNode(t);
        stackArrayPush(&stack, &t->right);
        t = t->left;
        goto l;

    s:
        if (stackArrayIsEmpty(&stack))
            goto x;

        stackArrayPop(&stack, &t);
        goto l;

    x:
        stackArrayDeinit(&stack);
}

/* ******************************************************************************** */

void preOrderRR3(struct treeNode* t)
{
    struct stackArray stack;

    if (!stackArrayInit(&stack, sizeof(struct treeNode*), 50))
        return;

    l:
        while (t != NULL) {
            visitTreeNode(t);
            stackArrayPush(&stack, &t->right);
            t = t->left;
        }

        if (stackArrayIsEmpty(&stack))
            goto x;

        stackArrayPop(&stack, &t);
        goto l;

    x:
        stackArrayDeinit(&stack);
}

/* ******************************************************************************** */

void preOrderRR4(struct treeNode* t)
{
    struct stackArray stack;

    if (!stackArrayInit(&stack, sizeof(struct treeNode*), 50))
        return;

    stackArrayPush(&stack, &t);

    while (!stackArrayIsEmpty(&stack)) {
        stackArrayPop(&stack, &t);

        while (t != NULL) {
            visitTreeNode(t);
            stackArrayPush(&stack, &t->right);
            t = t->left;
        }
    }

    stackArrayDeinit(&stack);
}

/* ******************************************************************************** */
