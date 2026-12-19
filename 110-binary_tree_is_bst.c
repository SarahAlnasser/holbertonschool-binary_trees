#include "binary_trees.h"

/**
 * check_limits - Checks that every value is between two other values
 * @tree: Pointer to the current node
 * @low: Node whose value must be smaller, or NULL if there is no limit
 * @high: Node whose value must be bigger, or NULL if there is no limit
 *
 * Return: 1 if all the values are valid, 0 otherwise
 */
int check_limits(const binary_tree_t *tree, const binary_tree_t *low,
		 const binary_tree_t *high)
{
	if (tree == NULL)
		return (1);
	if (low != NULL && tree->n <= low->n)
		return (0);
	if (high != NULL && tree->n >= high->n)
		return (0);

	return (check_limits(tree->left, low, tree) &&
		check_limits(tree->right, tree, high));
}

/**
 * binary_tree_is_bst - Checks if a binary tree is a valid BST
 * @tree: Pointer to the root node of the tree to check
 *
 * Return: 1 if tree is a valid BST, 0 otherwise or if tree is NULL
 */
int binary_tree_is_bst(const binary_tree_t *tree)
{
	if (tree == NULL)
		return (0);

	return (check_limits(tree, NULL, NULL));
}
