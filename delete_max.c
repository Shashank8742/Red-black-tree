/*******************************************************************************************************************************************************************
*Title			: Delete Maximum
*Description		: This function deletes the maximum data from the given Red Black tree.
*Prototype		: int delete_maximum(tree_t **root);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/
#include "rbt.h"

int delete_maximum(tree_t **root)
{
    tree_t *temp;
    data_t max;

    if (root == NULL || *root == NULL)
    {
        printf("Error: Tree is empty. Cannot delete maximum.\n");
        return FAILURE;
    }

    temp = *root;

    /* Find rightmost node */
    while (temp->right != NULL)
    {
        temp = temp->right;
    }

    max = temp->data;

    /* Delete maximum node */
    return delete(root, max);
}
