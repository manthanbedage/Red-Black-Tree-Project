
#include "rbt.h"

extern int status;

/* Return color of a node */
static int getColor(Node *node, Tree *t)
{
    if(node == NULL || node == t->NIL)
        return BLACK;

    return node->color;
}

/* Replace one subtree with another */
static void transplant(Tree *t, Node *u, Node *v)
{
    if(u->parent == NULL)
        t->root = (v == t->NIL) ? NULL : v;

    else if(u == u->parent->left)
        u->parent->left = v;

    else
        u->parent->right = v;

    v->parent = u->parent;
}

/* Find minimum node */
static Node* minimum(Node *root, Tree *t)
{
    while(root->left != t->NIL)
        root = root->left;

    return root;
}

/* Fix Red-Black Tree after deletion */
static void fixDelete(Tree *t, Node *x)
{
    while(x != t->root && getColor(x, t) == BLACK)
    {
        Node *parent = x->parent;

        if(x == parent->left)
        {
            Node *w = parent->right;

            if(getColor(w, t) == RED)
            {
                w->color = BLACK;
                parent->color = RED;
                leftRotate(parent, t);
                w = parent->right;
            }

            if(getColor(w->left, t) == BLACK &&
               getColor(w->right, t) == BLACK)
            {
                if(w != t->NIL)
                    w->color = RED;

                x = parent;
            }
            else
            {
                if(getColor(w->right, t) == BLACK)
                {
                    if(w->left != t->NIL)
                        w->left->color = BLACK;

                    if(w != t->NIL)
                        w->color = RED;

                    rightRotate(w, t);
                    w = parent->right;
                }

                if(w != t->NIL)
                    w->color = parent->color;

                parent->color = BLACK;

                if(w->right != t->NIL)
                    w->right->color = BLACK;

                leftRotate(parent, t);
                x = (t->root == NULL) ? t->NIL : t->root;
            }
        }
        else
        {
            Node *w = parent->left;

            if(getColor(w, t) == RED)
            {
                w->color = BLACK;
                parent->color = RED;
                rightRotate(parent, t);
                w = parent->left;
            }

            if(getColor(w->right, t) == BLACK &&
               getColor(w->left, t) == BLACK)
            {
                if(w != t->NIL)
                    w->color = RED;

                x = parent;
            }
            else
            {
                if(getColor(w->left, t) == BLACK)
                {
                    if(w->right != t->NIL)
                        w->right->color = BLACK;

                    if(w != t->NIL)
                        w->color = RED;

                    leftRotate(w, t);
                    w = parent->left;
                }

                if(w != t->NIL)
                    w->color = parent->color;

                parent->color = BLACK;

                if(w->left != t->NIL)
                    w->left->color = BLACK;

                rightRotate(parent, t);
                x = (t->root == NULL) ? t->NIL : t->root;
            }
        }
    }

    if(x != t->NIL)
        x->color = BLACK;
}

/* Delete node */
Node* delete(int data, Node *root, Tree *t)
{
    Node *z = root;

    while(z != NULL && z != t->NIL && z->data != data)
    {
        if(data > z->data)
            z = z->right;
        else
            z = z->left;
    }

    if(z == NULL || z == t->NIL)
    {
        status = 0;
        return root;
    }

    Node *y = z;
    Node *x;

    int originalColor = y->color;

    if(z->left == t->NIL)
    {
        x = z->right;
        transplant(t, z, z->right);
    }
    else if(z->right == t->NIL)
    {
        x = z->left;
        transplant(t, z, z->left);
    }
    else
    {
        y = minimum(z->right, t);
        originalColor = y->color;
        x = y->right;

        if(y->parent == z)
            x->parent = y;
        else
        {
            transplant(t, y, y->right);

            y->right = z->right;
            y->right->parent = y;
        }

        transplant(t, z, y);

        y->left = z->left;
        y->left->parent = y;

        y->color = z->color;
    }

    free(z);

    if(originalColor == BLACK && t->root != NULL)
        fixDelete(t, x);

    if(t->root != NULL)
    {
        t->root->color = BLACK;
        t->root->parent = NULL;
    }

    status = 1;

    return t->root;
}
