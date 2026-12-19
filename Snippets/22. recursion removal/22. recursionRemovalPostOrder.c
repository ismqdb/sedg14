
/* ******************************************************************************** */

#include "./22. recursionRemovalPostOrder.h"

/* ******************************************************************************** */

void postOrderRR0(struct treeNode* t)
{
    if (t != NULL) {
        postOrderRR0(t->left);
        postOrderRR0(t->right);
        visitTreeNode(t);
    }
}

/* ******************************************************************************** */

void postOrderRR1(struct treeNode* t)
{
    struct stackArray stack;
    struct treeNode* temp;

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

        if (t->right == NULL) {
            if (stackArrayIsEmpty(&stack)) {
                visitTreeNode(t);
                goto x;
            }
        }
        else {
            stackArrayPush(&stack, &t);
            temp = t->right;
            t->right = NULL;
            t = temp;
            goto l;
        }

        visitTreeNode(t);
        goto r;

    x:
        stackArrayDeinit(&stack);
        return;
}

/* ******************************************************************************** */
