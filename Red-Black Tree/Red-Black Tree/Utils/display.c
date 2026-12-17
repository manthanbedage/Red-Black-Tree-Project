#include "rbt.h"

void inorder(Node *root, Tree *t)
{
    if(root == NULL || root == t->NIL)
        return;

    inorder(root->left, t);

    printf("%d(%c)-> ", root->data,
           root->color == BLACK ? 'B' : 'R');

    inorder(root->right, t);
}