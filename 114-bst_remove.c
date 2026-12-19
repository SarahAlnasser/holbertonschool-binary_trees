#include "binary_trees.h"

/**
 * unlink_node - Removes and frees a node that has at most one child
 * @root: Pointer to the root node of the tree
 * @node: Pointer to the node to remove
 *
 * Return: Pointer to the root node of the tree after the removal
 */
bst_t *unlink_node(bst_t *root, bst_t *node)
{
	bst_t *child = node->left != NULL ? node->left : node->right;
	bst_t *parent = node->parent;

	if (child != NULL)
		child->parent = parent;
	if (parent != NULL)
	{
		if (parent->left == node)
			parent->left = child;
		else
			parent->right = child;
	}

	free(node);

	return (root == node ? child : root);
}

/**
 * bst_remove - Removes a node from a Binary Search Tree
 * @root: Pointer to the root node of the tree
 * @value: Value to remove from the tree
 *
 * Return: Pointer to the new root node of the tree
 */
bst_t *bst_remove(bst_t *root, int value)
{
	bst_t *node = root, *next;

	while (node != NULL && node->n != value)
		node = value < node->n ? node->left : node->right;

	if (node == NULL)
		return (root);

	if (node->left != NULL && node->right != NULL)
	{
		/* two children: take the value of the in-order successor */
		next = node->right;
		while (next->left != NULL)
			next = next->left;
		node->n = next->n;
		node = next;
	}

	return (unlink_node(root, node));
}
