#include "binary_trees.h"

/**
 * heap_size - Counts the nodes of a tree
 * @tree: Pointer to the root node of the tree
 *
 * Return: Number of nodes
 */
static size_t heap_size(const binary_tree_t *tree)
{
	if (tree == NULL)
		return (0);

	return (1 + heap_size(tree->left) + heap_size(tree->right));
}

/**
 * check_heap - Checks the position and the value of every node
 * @tree: Pointer to the current node
 * @index: Position of the node, counted level by level from 0
 * @size: Number of nodes in the whole tree
 * @max: Value of the parent, which can't be smaller than the node
 *
 * Return: 1 if every node is valid, 0 otherwise
 */
static int check_heap(const binary_tree_t *tree, size_t index, size_t size,
		      int max)
{
	if (tree == NULL)
		return (1);
	if (index >= size || tree->n > max)
		return (0);

	return (check_heap(tree->left, 2 * index + 1, size, tree->n) &&
		check_heap(tree->right, 2 * index + 2, size, tree->n));
}

/**
 * binary_tree_is_heap - Checks if a binary tree is a valid Max Binary Heap
 * @tree: Pointer to the root node of the tree to check
 *
 * Return: 1 if tree is a valid heap, 0 otherwise or if tree is NULL
 */
int binary_tree_is_heap(const binary_tree_t *tree)
{
	if (tree == NULL)
		return (0);

	return (check_heap(tree, 0, heap_size(tree), tree->n));
}
