
/********************************************************************
 * Title       : Red Black Tree Insertion
 * Description : Insert a node and maintain Red Black properties
 ********************************************************************/


#include "rbt.h"

/* Find the parent of a given node */
static tree_t *find_parent(tree_t *root, tree_t *node)
{
    tree_t *parent = NULL;

    while (root != NULL && root != node)
    {
        parent = root;

        if (node->data < root->data)
            root = root->left;
        else
            root = root->right;
    }

    return parent;
}

/* Return the color of a node */
static int get_color(tree_t *node)
{
    if (node == NULL)
        return black;

    return node->color;
}

/* Left rotation */
static void left_rotate(tree_t **root, tree_t *x)
{
    tree_t *y = x->right;
    tree_t *parent = find_parent(*root, x);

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
static void right_rotate(tree_t **root, tree_t *x)
{
    tree_t *y = x->left;
    tree_t *parent = find_parent(*root, x);

    x->left = y->right;

    y->right = x;

    if (parent == NULL)
        *root = y;
    else if (parent->left == x)
        parent->left = y;
    else
        parent->right = y;
}

/* Fix Red-Black Tree after insertion */
static void fix_insert(tree_t **root, tree_t *z)
{
    tree_t *parent;
    tree_t *grandparent;
    tree_t *uncle;

    while (z != *root)
    {
        parent = find_parent(*root, z);

        if (parent == NULL || parent->color == black)
            break;

        grandparent = find_parent(*root, parent);

        if (grandparent == NULL)
            break;

        /* Parent is the left child of grandparent */
        if (parent == grandparent->left)
        {
            uncle = grandparent->right;

            /* Case 1: Uncle is red */
            if (get_color(uncle) == red)
            {
                parent->color = black;
                uncle->color = black;
                grandparent->color = red;

                z = grandparent;
            }
            else
            {
                /* Case 2: Z is the right child */
                if (z == parent->right)
                {
                    z = parent;
                    left_rotate(root, z);

                    parent = find_parent(*root, z);
                    grandparent = find_parent(*root, parent);
                }

                /* Case 3: Z is the left child */
                parent->color = black;
                grandparent->color = red;

                right_rotate(root, grandparent);
            }
        }
        else
        {
            uncle = grandparent->left;

            /* Case 1: Uncle is red */
            if (get_color(uncle) == red)
            {
                parent->color = black;
                uncle->color = black;
                grandparent->color = red;

                z = grandparent;
            }
            else
            {
                /* Case 2: Z is the left child */
                if (z == parent->left)
                {
                    z = parent;
                    right_rotate(root, z);

                    parent = find_parent(*root, z);
                    grandparent = find_parent(*root, parent);
                }

                /* Case 3: Z is the right child */
                parent->color = black;
                grandparent->color = red;

                left_rotate(root, grandparent);
            }
        }
    }

    /* Root must always be black */
    (*root)->color = black;
}

/* Insert a new element */
int insert(tree_t **root, data_t item)
{
    tree_t *new_node;
    tree_t *temp;
    tree_t *parent = NULL;

    if (root == NULL)
    {
        printf("Error: Invalid root pointer.\n");
        return FAILURE;
    }

    temp = *root;

    /* Find insertion position and check duplicates */
    while (temp != NULL)
    {
        parent = temp;

        if (item == temp->data)
        {
            printf("Error: Duplicate element %d cannot be inserted.\n",item);
            return FAILURE;
        }
        else if (item < temp->data)
            temp = temp->left;

        else
            temp = temp->right;
    }

    /* Allocate memory for new node */
    new_node = malloc(sizeof(tree_t));

    if (new_node == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        return FAILURE;
    }

    new_node->data = item;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->color = red;

    /* Attach new node to the tree */
    if (parent == NULL)
        *root = new_node;

    else if (item < parent->data)
        parent->left = new_node;

    else
        parent->right = new_node;

    /* Restore Red-Black Tree properties */
    fix_insert(root, new_node);

    return SUCCESS;
}
