#include "rbt.h"

#define SPACE 10

/* Recursive function to print the tree */
static void print_tree_recursive(tree_t *root, int space)
{
    int i;

    if (root == NULL)
        return;

    /* Increase distance between levels */
    space += SPACE;

    /* Print right subtree first */
    print_tree_recursive(root->right, space);

    printf("\n");

    /* Print spaces */
    for (i = SPACE; i < space; i++)
        printf(" ");

    /* Print node data and color */
    if (root->color == red)
        printf("%d(R)\n", root->data);
    else
        printf("%d(B)\n", root->data);

    /* Print left subtree */
    print_tree_recursive(root->left, space);
}

/* Public function to print the tree */
void print_tree(tree_t *root)
{
    if (root == NULL)
    {
        printf("Tree is empty\n");
        return;
    }

    printf("\nRed-Black Tree:\n");
    print_tree_recursive(root, 0);
    printf("\n");
}
