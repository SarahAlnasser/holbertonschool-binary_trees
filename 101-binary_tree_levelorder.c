#include "binary_trees.h"

/**
 * visit_level - Calls a function for every node of one level
 * @tree: Pointer to the root node of the tree
 * @level: Number of levels left to go down
 * @func: Pointer to the function to call
 *
 * Return: 1 if the level has at least one node, 0 otherwise
 */
int visit_level(const binary_tree_t *tree, size_t level, void (*func)(int))
{
	int left, right;

	if (tree == NULL)
		return (0);

	if (level == 0)
	{
		func(tree->n);
		return (1);
	}

	left = visit_level(tree->left, level - 1, func);
	right = visit_level(tree->right, level - 1, func);

	return (left || right);
}

/**
 * binary_tree_levelorder - Goes through a tree using level-order traversal
 * @tree: Pointer to the root node of the tree to traverse
 * @func: Pointer to the function to call for each node
 */
void binary_tree_levelorder(const binary_tree_t *tree, void (*func)(int))
{
	size_t level = 0;

	if (tree == NULL || func == NULL)
		return;

	while (visit_level(tree, level, func))
		level++;
}
