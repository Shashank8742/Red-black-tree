/***************************************************************************************************************************************************************
*Title		: This the header file for the Red Black Tree
****************************************************************************************************************************************************************/
#ifndef RBT_H
#define RBT_H
#define SUCCESS 0
#define FAILURE -1

#include<stdio.h>
#include<stdlib.h>

typedef int data_t;

typedef struct node
{
	struct node *left;
	data_t data;
	struct node *right;
	int color;
}tree_t;

typedef enum
{
    red = 20,
    black
}colour;

/* keep all the prototypes of the functions here */
int find_minimum(tree_t **root, data_t *min);
int insert(tree_t **root, data_t item);
int find_maximum(tree_t **root, data_t *max);
int delete_minimum(tree_t **root);
int delete_maximum(tree_t **root);
int delete(tree_t **root, data_t item);
void print_tree(tree_t *root);

#endif
