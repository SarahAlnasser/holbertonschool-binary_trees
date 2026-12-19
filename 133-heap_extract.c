#include "binary_trees.h"

/**
 * heap_size - Counts the nodes of a heap
 * @heap: Pointer to the root node of the heap
 *
 * Return: Number of nodes
 */
static size_t heap_size(const heap_t *heap)
{
	if (heap == NULL)
		return (0);

	return (1 + heap_size(heap->left) + heap_size(heap->right));
}

/**
 * last_node - Finds the last level-order node of a heap
 * @root: Pointer to the root node of the heap
 *
 * Return: Pointer to the last node
 */
static heap_t *last_node(heap_t *root)
{
	size_t size = heap_size(root), bit = 1;

	while (bit * 2 <= size)
		bit *= 2;

	/* after the first bit: 0 means go left, 1 means go right */
	for (bit /= 2; bit > 0; bit /= 2)
		root = (size & bit) ? root->right : root->left;

	return (root);
}

/**
 * move_down - Moves a value down until the heap is valid again
 * @node: Pointer to the node that holds the value
 */
static void move_down(heap_t *node)
{
	heap_t *child;
	int value = node->n;

	while (node->left != NULL)
	{
		child = node->left;
		if (node->right != NULL && node->right->n > child->n)
			child = node->right;
		if (child->n <= value)
			break;

		node->n = child->n;
		child->n = value;
		node = child;
	}
}

/**
 * heap_extract - Extracts the root node of a Max Binary Heap
 * @root: Double pointer to the root node of the heap
 *
 * Return: Value stored in the root node, or 0 on failure
 */
int heap_extract(heap_t **root)
{
	heap_t *last;
	int value;

	if (root == NULL || *root == NULL)
		return (0);

	value = (*root)->n;
	last = last_node(*root);

	if (last == *root)
		*root = NULL;
	else
	{
		(*root)->n = last->n;
		if (last->parent->right == last)
			last->parent->right = NULL;
		else
			last->parent->left = NULL;
		move_down(*root);
	}
	free(last);

	return (value);
}
