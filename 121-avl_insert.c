#include "binary_trees.h"

/**
 * rebalance_up - Rebalances every node from a given node up to the root
 * @node: Pointer to the first node to check
 * @root: Pointer to the current root node
 *
 * Return: Pointer to the root node after the rotations
 */
static avl_t *rebalance_up(avl_t *node, avl_t *root)
{
	int balance;

	for (; node != NULL; node = node->parent)
	{
		balance = binary_tree_balance(node);
		if (balance > 1)
		{
			if (binary_tree_balance(node->left) < 0)
				binary_tree_rotate_left(node->left);
			node = binary_tree_rotate_right(node);
		}
		else if (balance < -1)
		{
			if (binary_tree_balance(node->right) > 0)
				binary_tree_rotate_right(node->right);
			node = binary_tree_rotate_left(node);
		}
		root = node;
	}

	return (root);
}

/**
 * avl_insert - Inserts a value in an AVL tree
 * @tree: Double pointer to the root node of the AVL tree
 * @value: Value to store in the new node
 *
 * Return: Pointer to the new node, or NULL on failure or duplicate
 */
avl_t *avl_insert(avl_t **tree, int value)
{
	avl_t *node, *parent = NULL;

	if (tree == NULL)
		return (NULL);

	for (node = *tree; node != NULL;)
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

	*tree = rebalance_up(parent, *tree);

	return (node);
}
