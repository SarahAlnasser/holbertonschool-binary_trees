#include "binary_trees.h"

/**
 * bst_search - Searches for a value in a Binary Search Tree
 * @tree: Pointer to the root node of the BST to search
 * @value: Value to search for
 *
 * Return: Pointer to the node with the value, or NULL if it isn't found
 */
bst_t *bst_search(const bst_t *tree, int value)
{
	while (tree != NULL && tree->n != value)
		tree = value < tree->n ? tree->left : tree->right;

	return ((bst_t *)tree);
}
