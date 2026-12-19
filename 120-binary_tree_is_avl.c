#include "binary_trees.h"

/**
 * check_avl - Checks the values and the balance of a tree in one pass
 * @tree: Pointer to the current node
 * @low: Node whose value must be smaller, or NULL if there is no limit
 * @high: Node whose value must be bigger, or NULL if there is no limit
 *
 * Return: Number of levels in the tree, or -1 if it isn't a valid AVL
 */
static int check_avl(const binary_tree_t *tree, const binary_tree_t *low,
		     const binary_tree_t *high)
{
	int left, right;

	if (tree == NULL)
		return (0);

	if ((low != NULL && tree->n <= low->n) ||
	    (high != NULL && tree->n >= high->n))
		return (-1);

	left = check_avl(tree->left, low, tree);
	right = check_avl(tree->right, tree, high);

	if (left == -1 || right == -1 || left - right > 1 || right - left > 1)
		return (-1);

	return (1 + (left > right ? left : right));
}

/**
 * binary_tree_is_avl - Checks if a binary tree is a valid AVL tree
 * @tree: Pointer to the root node of the tree to check
 *
 * Return: 1 if tree is a valid AVL tree, 0 otherwise or if tree is NULL
 */
int binary_tree_is_avl(const binary_tree_t *tree)
{
	return (check_avl(tree, NULL, NULL) > 0);
}
