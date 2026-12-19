
/* ******************************************************************************** */

#include "./22. recursionRemovalInOrder.h"

/* ******************************************************************************** */

void inOrderRR0(struct treeNode* t)
{
    if (t != NULL) {
        inOrderRR0(t->left);
        visitTreeNode(t);
        inOrderRR0(t->right);
    }
}

/* ******************************************************************************** */

void inOrderRR1(struct treeNode* t)
{
    struct stackArray stack;

    if (!stackArrayInit(&stack, sizeof(struct treeNode*), 50))
        return;

    l:
        if (t == NULL)
            goto r;

        stackArrayPush(&stack, &t);
        t = t->left;
        goto l;

    r:
        if (!stackArrayPop(&stack, &t))
            goto x;

        visitTreeNode(t);

        if (t->right == NULL) {
            if (stackArrayIsEmpty(&stack))
                goto x;
        }
        else {
            t = t->right;
            goto l;
        }

        goto r;

    x:
        stackArrayDeinit(&stack);
        return;
}

/* ******************************************************************************** */
