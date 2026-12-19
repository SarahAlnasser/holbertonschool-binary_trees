#include "binary_trees.h"

/**
 * bst_insert - Inserts a value in a Binary Search Tree
 * @tree: Double pointer to the root node of the BST
 * @value: Value to store in the new node
 *
 * Return: Pointer to the new node, or NULL on failure or duplicate
 */
bst_t *bst_insert(bst_t **tree, int value)
{
	bst_t *node, *parent = NULL;

	if (tree == NULL)
		return (NULL);

	node = *tree;
	while (node != NULL)
	{
		if (value == node->n)
			return (NULL);

		parent = node;
		node = value < node->n ? node->left : node->right;
	}

	node = binary_tree_node(parent, value);
	if (node == NULL)
		return (NULL);

	if (parent == NULL)
		*tree = node;
	else if (value < parent->n)
		parent->left = node;
	else
		parent->right = node;

	return (node);
}
