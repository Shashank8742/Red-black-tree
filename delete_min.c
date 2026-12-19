/*******************************************************************************************************************************************************************
*Title			: Delete Minimum
*Description		: This function deletes the minimum data from the given Red Black tree.
*Prototype		: int delete_minimum(tree_t **root);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

int delete_minimum(tree_t **root)
{
    tree_t *temp;
    data_t min;

    if (root == NULL || *root == NULL)
    {
        printf("Error: Tree is empty. Cannot delete minimum.\n");
        return FAILURE;
    }

    temp = *root;

    /* Find leftmost node */
    while (temp->left != NULL)
    {
        temp = temp->left;
    }

    min = temp->data;

    /* Delete minimum node */
    return delete(root, min);
}
