#include "binary_trees.h"

/**
 * count_nodes - Counts the nodes of a tree
 * @tree: Pointer to the root node of the tree
 *
 * Return: Number of nodes
 */
size_t count_nodes(const binary_tree_t *tree)
{
	if (tree == NULL)
		return (0);

	return (1 + count_nodes(tree->left) + count_nodes(tree->right));
}

/**
 * check_positions - Checks that no node is placed after an empty position
 * @tree: Pointer to the current node
 * @index: Position of the node, counted level by level from 0
 * @size: Number of nodes in the whole tree
 *
 * Return: 1 if every position is valid, 0 otherwise
 */
int check_positions(const binary_tree_t *tree, size_t index, size_t size)
{
	if (tree == NULL)
		return (1);
	if (index >= size)
		return (0);

	return (check_positions(tree->left, 2 * index + 1, size) &&
		check_positions(tree->right, 2 * index + 2, size));
}

/**
 * binary_tree_is_complete - Checks if a binary tree is complete
 * @tree: Pointer to the root node of the tree to check
 *
 * Return: 1 if the tree is complete, 0 otherwise or if tree is NULL
 */
int binary_tree_is_complete(const binary_tree_t *tree)
{
	if (tree == NULL)
		return (0);

	return (check_positions(tree, 0, count_nodes(tree)));
}
