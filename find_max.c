/*******************************************************************************************************************************************************************
*Title			: Find Maximum
*Description		: This function finds the maximum data from the given Red Black tree.
*Prototype		: int find_maximum(tree_t **root, data_t *max);
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: max – Maximum data present in the tree is collected via this pointer.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/

#include "rbt.h"

int find_maximum(tree_t **root, data_t *max)
{
    tree_t *temp = *root;

    /* Check whether tree is empty */
    if (root == NULL || *root == NULL || max == NULL)
        return FAILURE;

    /* Traverse to the rightmost node */
    while (temp->right != NULL)
        temp = temp->right;

    /* Store maximum value */
    *max = temp->data;

    return SUCCESS;
}

