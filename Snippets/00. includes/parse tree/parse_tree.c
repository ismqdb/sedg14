/* ******************************************************************************** */

#include "./parse_tree.h"

/* ******************************************************************************** */

struct treeNode* buildParseTree(){
    struct treeNode *x;
    char c;

    struct stackArray stack;
    stackArrayInit(&stack, sizeof(int), 16);

    while(1){
        c = getchar();

        if(c == EOF || c == '\n')
            break;

        if(c == '(' || c == ')' || c == ' ')
            continue;

        x = treeNodeInitChar(c);

        if(c == '+' || c == '*'){
            if(!stackArrayIsEmpty(&stack)){
                stackArrayPop(&stack, &x->right);
            }
            if(!stackArrayIsEmpty(&stack)){
                stackArrayPop(&stack, &x->left);
            }
        }

        stackArrayPush(&stack, &x);
    }

    struct treeNode *returnValue;
    stackArrayPop(&stack, returnValue);
    return returnValue;
}

/* ******************************************************************************** */