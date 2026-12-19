/*******************************************************************************************************************************************************************
*Title			: Deletion
*Description		: This function performs deleting of the given data from the given Red Black tree.
*Prototype		: int delete(tree_t **root, data_t item); 
*Input Parameters	: root – Pointer to the root node of the Red Black tree.
			: item – Data to be deleted from the Red Black tree.
*Output			: Status (SUCCESS / FAILURE)
*******************************************************************************************************************************************************************/


#include "rbt.h"

/* Get node color */
static int get_color(tree_t *node)
{
    if (node == NULL)
        return black;

    return node->color;
}

/* Find parent of a node */
static tree_t *find_parent(tree_t *root, tree_t *target)
{
    tree_t *parent = NULL;
    tree_t *temp = root;

    if (target == NULL)
        return NULL;

    while (temp != NULL && temp != target)
    {
        parent = temp;

        if (target->data < temp->data)
            temp = temp->left;
        else
            temp = temp->right;
    }

    return parent;
}

/* Left rotation */
static void left_rotate(tree_t **root, tree_t *x, tree_t *parent)
{
    tree_t *y = x->right;

    x->right = y->left;
    y->left = x;

    if (parent == NULL)
        *root = y;
    else if (parent->left == x)
        parent->left = y;
    else
        parent->right = y;
}

/* Right rotation */
static void right_rotate(tree_t **root, tree_t *x, tree_t *parent)
{
    tree_t *y = x->left;

    x->left = y->right;
    y->right = x;

    if (parent == NULL)
        *root = y;
    else if (parent->left == x)
        parent->left = y;
    else
        parent->right = y;
}

/* Replace one subtree with another */
static void transplant(tree_t **root, tree_t *u, tree_t *v)
{
    tree_t *parent = find_parent(*root, u);

    if (parent == NULL)
        *root = v;
    else if (parent->left == u)
        parent->left = v;
    else
        parent->right = v;
}

/* Find minimum node */
static tree_t *minimum_node(tree_t *node)
{
    while (node->left != NULL)
        node = node->left;

    return node;
}

/* Fix Red-Black Tree after deletion */
static void fix_delete(tree_t **root, tree_t *x, tree_t *parent)
{
    while (x != *root && get_color(x) == black)
    {
        if (parent == NULL)
            break;

        /* x is left child */
        if (x == parent->left)
        {
            tree_t *sibling = parent->right;

            /* Case 1: Sibling is RED */
            if (get_color(sibling) == red)
            {
                sibling->color = black;
                parent->color = red;

                left_rotate(root, parent,
                            find_parent(*root, parent));

                sibling = parent->right;
            }

            /* Case 2: Both sibling children are BLACK */
            if (sibling == NULL ||
                (get_color(sibling->left) == black &&
                 get_color(sibling->right) == black))
            {
                if (sibling != NULL)
                    sibling->color = red;

                x = parent;
                parent = find_parent(*root, x);
            }
            else
            {
                /* Case 3: Sibling's right child is BLACK */
                if (get_color(sibling->right) == black)
                {
                    if (sibling->left != NULL)
                        sibling->left->color = black;

                    sibling->color = red;

                    right_rotate(root, sibling, parent);

                    sibling = parent->right;
                }

                /* Case 4: Sibling's right child is RED */
                sibling->color = parent->color;
                parent->color = black;

                if (sibling->right != NULL)
                    sibling->right->color = black;

                left_rotate(root, parent,
                            find_parent(*root, parent));

                x = *root;
                parent = NULL;
            }
        }
        else
        {
            /* x is right child */
            tree_t *sibling = parent->left;

            /* Case 1: Sibling is RED */
            if (get_color(sibling) == red)
            {
                sibling->color = black;
                parent->color = red;

                right_rotate(root, parent,
                             find_parent(*root, parent));

                sibling = parent->left;
            }

            /* Case 2: Both sibling children are BLACK */
            if (sibling == NULL ||
                (get_color(sibling->left) == black &&
                 get_color(sibling->right) == black))
            {
                if (sibling != NULL)
                    sibling->color = red;

                x = parent;
                parent = find_parent(*root, x);
            }
            else
            {
                /* Case 3: Sibling's left child is BLACK */
                if (get_color(sibling->left) == black)
                {
                    if (sibling->right != NULL)
                        sibling->right->color = black;

                    sibling->color = red;

                    left_rotate(root, sibling, parent);

                    sibling = parent->left;
                }

                /* Case 4: Sibling's left child is RED */
                sibling->color = parent->color;
                parent->color = black;

                if (sibling->left != NULL)
                    sibling->left->color = black;

                right_rotate(root, parent,
                             find_parent(*root, parent));

                x = *root;
                parent = NULL;
            }
        }
    }

    if (x != NULL)
        x->color = black;

    if (*root != NULL)
        (*root)->color = black;
}

/* Delete a node from Red-Black Tree */
int delete(tree_t **root, data_t item)
{
    tree_t *z;
    tree_t *y;
    tree_t *x;
    tree_t *x_parent;
    int original_color;

    if (root == NULL || *root == NULL)
    {
        printf("Error: Tree is empty. Cannot delete %d.\n", item);
        return FAILURE;
    }

    /* Search for the node */
    z = *root;

    while (z != NULL && z->data != item)
    {
        if (item < z->data)
            z = z->left;
        else
            z = z->right;
    }

    /* Data not found */
    if (z == NULL)
    {
        printf("Error: Data %d not found in the tree. Cannot delete.\n",
               item);
        return FAILURE;
    }

    y = z;
    original_color = y->color;

    /* Case 1: No left child */
    if (z->left == NULL)
    {
        x = z->right;
        x_parent = find_parent(*root, z);

        transplant(root, z, z->right);

        if (x != NULL)
            x_parent = find_parent(*root, x);
    }

    /* Case 2: No right child */
    else if (z->right == NULL)
    {
        x = z->left;
        x_parent = find_parent(*root, z);

        transplant(root, z, z->left);

        if (x != NULL)
            x_parent = find_parent(*root, x);
    }

    /* Case 3: Two children */
    else
    {
        y = minimum_node(z->right);
        original_color = y->color;
        x = y->right;

        if (find_parent(*root, y) == z)
        {
            x_parent = y;
        }
        else
        {
            x_parent = find_parent(*root, y);

            transplant(root, y, y->right);

            y->right = z->right;
        }

        transplant(root, z, y);

        y->left = z->left;
        y->color = z->color;

        if (x != NULL)
            x_parent = find_parent(*root, x);
    }

    free(z);

    /* Fix Red-Black Tree properties */
    if (original_color == black)
        fix_delete(root, x, x_parent);

    printf("Delete successful: Data %d deleted from the tree.\n", item);

    return SUCCESS;
}


