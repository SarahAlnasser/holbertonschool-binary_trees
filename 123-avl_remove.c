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
 * avl_remove - Removes a node from an AVL tree
 * @root: Pointer to the root node of the tree
 * @value: Value to remove from the tree
 *
 * Return: Pointer to the new root node of the tree after rebalancing
 */
avl_t *avl_remove(avl_t *root, int value)
{
	avl_t *node = root, *next, *child, *parent;

	while (node != NULL && node->n != value)
		node = value < node->n ? node->left : node->right;
	if (node == NULL)
		return (root);

	if (node->left != NULL && node->right != NULL)
	{
		/* two children: take the value of the in-order successor */
		for (next = node->right; next->left != NULL;)
			next = next->left;
		node->n = next->n;
		node = next;
	}

	child = node->left != NULL ? node->left : node->right;
	parent = node->parent;
	if (child != NULL)
		child->parent = parent;
	if (parent == NULL)
		root = child;
	else if (parent->left == node)
		parent->left = child;
	else
		parent->right = child;

	free(node);

	return (rebalance_up(parent, root));
}
