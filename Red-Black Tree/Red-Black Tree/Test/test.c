/*
Name-Manthan Annaso Bedage
Project Name-Red-Black Tree
Date-16-12-2026
*/
#include "rbt.h"

extern int status;

int main()
{
    Tree *rbt = malloc(sizeof(Tree));

    if(rbt == NULL)
        return 1;

    rbt->NIL = malloc(sizeof(Node));

    if(rbt->NIL == NULL)
    {
        free(rbt);
        return 1;
    }

    rbt->NIL->data = 0;
    rbt->NIL->color = BLACK;
    rbt->NIL->left = rbt->NIL;
    rbt->NIL->right = rbt->NIL;
    rbt->NIL->parent = NULL;

    rbt->root = NULL;

    int choice, data, n, i;
    Pair ans;

    while(1)
    {
        printf("\n1. Create a tree\n");
        printf("2. Display\n");
        printf("3. Search a node\n");
        printf("4. Find Maximum node in Tree\n");
        printf("5. Find Minimum node in Tree\n");
        printf("6. Deletion\n");
        printf("7. Delete Minimum node\n");
        printf("8. Delete Maximum Node\n");
        printf("9. Exit\n");

        printf("\nEnter the choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("Enter number of nodes: ");
                scanf("%d", &n);

                printf("Enter the elements: ");

                for(i = 0; i < n; i++)
                {
                    scanf("%d", &data);
                    insert(data, rbt);
                }
                break;

            case 2:
                if(rbt->root == NULL)
                    printf("Tree is Empty !!\n");
                else
                {
                    printf("Printing\n");
                    inorder(rbt->root, rbt);
                    printf("\n");
                }
                break;

            case 3:
                printf("Enter the data to search: ");
                scanf("%d", &data);

                ans = search(data, rbt);

                if(ans.color == -1)
                    printf("Tree is Empty !!\n");
                else if(ans.color == 0 && ans.data == 0)
                    printf("Data not found !!\n");
                else
                    printf("Data found %d(%c)\n",
                           ans.data,
                           ans.color == BLACK ? 'B' : 'R');
                break;

            case 4:
                ans = findMax(rbt);

                if(ans.data != -1)
                    printf("Maximum node: %d(%c)\n",
                           ans.data,
                           ans.color == BLACK ? 'B' : 'R');
                break;

            case 5:
                ans = findMin(rbt);

                if(ans.data != -1)
                    printf("Minimum node: %d(%c)\n",
                           ans.data,
                           ans.color == BLACK ? 'B' : 'R');
                break;

            case 6:
                printf("Enter the data to delete: ");
                scanf("%d", &data);

                rbt->root = delete(data, rbt->root, rbt);

                if(status)
                    printf("Node deleted successfully\n");
                else
                    printf("Data not found !!\n");
                break;

            case 7:
                ans = findMin(rbt);

                if(ans.data != -1)
                {
                    rbt->root = delete(ans.data, rbt->root, rbt);
                    printf("Minimum node deleted successfully\n");
                }
                break;

            case 8:
                ans = findMax(rbt);

                if(ans.data != -1)
                {
                    rbt->root = delete(ans.data, rbt->root, rbt);
                    printf("Maximum node deleted successfully\n");
                }
                break;

            case 9:
                deleteBST(rbt);
                free(rbt->NIL);
                free(rbt);
                return 0;

            default:
                printf("Invalid choice !!\n");
        }
    }
}
