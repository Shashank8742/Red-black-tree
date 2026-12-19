
/********************************************************************
 * Title       : Red Black Tree Insertion
 * Description : Insert a node and maintain Red Black properties
 ********************************************************************/


#include "rbt.h"

//  Left rotation 
static void left_rotate(tree_t **root, tree_t *x, tree_t *x_parent)
{
    tree_t *y = x->right;

    x->right = y->left;
    y->left = x;

    if (x_parent == NULL)
        *root = y;
    else if (x_parent->left == x)
        x_parent->left = y;
    else
        x_parent->right = y;
}

//  Right rotation 
static void right_rotate(tree_t **root, tree_t *x, tree_t *x_parent)
{
    tree_t *y = x->left;

    x->left = y->right;
    y->right = x;

    if (x_parent == NULL)
        *root = y;
    else if (x_parent->left == x)
        x_parent->left = y;
    else
        x_parent->right = y;
}

// Fix Red-Black Tree violations after insertion 
static void fix_insert(tree_t **root, tree_t **stack, int count)
{
    int z_index = count - 1;

    while (z_index >= 2)
    {
        tree_t *z = stack[z_index];
        tree_t *parent = stack[z_index - 1];
        tree_t *grandparent = stack[z_index - 2];
        tree_t *great_grandparent = NULL;
        tree_t *uncle;

        if (z_index >= 3)
            great_grandparent = stack[z_index - 3];

        /* Parent is black: no violation */
        if (parent->color == black)
            break;

        /* Parent is the left child of grandparent */
        if (parent == grandparent->left)
        {
            uncle = grandparent->right;

            /* Case 1: Uncle is red */
            if (uncle != NULL && uncle->color == red)
            {
                parent->color = black;
                uncle->color = black;
                grandparent->color = red;

                z_index -= 2;
            }
            else
            {
                /* Case 2: Left-Right */
                if (z == parent->right)
                {
                    left_rotate(root, parent, grandparent);
                    parent = z;
                }

                /* Case 3: Left-Left */
                parent->color = black;
                grandparent->color = red;

                right_rotate(root, grandparent, great_grandparent);
                break;
            }
        }
        else
        {
            uncle = grandparent->left;

            /* Case 1: Uncle is red */
            if (uncle != NULL && uncle->color == red)
            {
                parent->color = black;
                uncle->color = black;
                grandparent->color = red;

                z_index -= 2;
            }
            else
            {
                /* Case 2: Right-Left */
                if (z == parent->left)
                {
                    right_rotate(root, parent, grandparent);
                    parent = z;
                }

                /* Case 3: Right-Right */
                parent->color = black;
                grandparent->color = red;

                left_rotate(root, grandparent, great_grandparent);
                break;
            }
        }
    }

    //  Root must always be black 
    if (*root != NULL)
        (*root)->color = black;
}


//  Insert a new node into the Red-Black Tree 
int insert(tree_t **root, data_t item)
{
    tree_t *new_node;
    tree_t *temp;
    tree_t *parent = NULL;
    tree_t **stack;
    int count = 0;
    int capacity = 16;

    /* Allocate new node */
    new_node = malloc(sizeof(tree_t));

    if (new_node == NULL)
        return FAILURE;

    new_node->data = item;
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->color = red;

    /* Allocate ancestor stack */
    stack = malloc(capacity * sizeof(tree_t *));

    if (stack == NULL)
    {
        free(new_node);
        return FAILURE;
    }

    temp = *root;

    /* Find the correct insertion position */
    while (temp != NULL)
    {
        /* Grow stack if required */
        if (count == capacity)
        {
            tree_t **new_stack;
            capacity *= 2;

            new_stack = realloc(stack, capacity * sizeof(tree_t *));

            if (new_stack == NULL)
            {
                free(stack);
                free(new_node);
                return FAILURE;
            }

            stack = new_stack;
        }

        stack[count++] = temp;

        parent = temp;

        if (item < temp->data)
            temp = temp->left;
        else if (item > temp->data)
            temp = temp->right;
        else
        {
            /* Duplicate value is not allowed */
            free(stack);
            free(new_node);
            return FAILURE;
        }
    }

    /* Ensure stack has space for the new node before linking it */
    if (count == capacity)
    {
        tree_t **new_stack;
        capacity *= 2;

        new_stack = realloc(stack, capacity * sizeof(tree_t *));

        if (new_stack == NULL)
        {
            free(stack);
            free(new_node);
            return FAILURE;
        }

        stack = new_stack;
    }

    /* Attach the new node */
    if (parent == NULL)
        *root = new_node;
    else if (item < parent->data)
        parent->left = new_node;
    else
        parent->right = new_node;

    stack[count++] = new_node;

    /* Restore Red-Black Tree properties */
    fix_insert(root, stack, count);

    free(stack);

    return SUCCESS;
}

