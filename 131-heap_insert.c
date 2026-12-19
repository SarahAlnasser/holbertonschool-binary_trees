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
 * new_node - Creates a node without children
 * @parent: Pointer to the parent node
 * @value: Value to store in the node
 *
 * Return: Pointer to the new node, or NULL on failure
 */
static heap_t *new_node(heap_t *parent, int value)
{
	heap_t *node = malloc(sizeof(heap_t));

	if (node != NULL)
	{
		node->n = value;
		node->parent = parent;
		node->left = NULL;
		node->right = NULL;
	}

	return (node);
}

/**
 * find_parent - Finds the parent of a position, counted from 1
 * @root: Pointer to the root node of the heap
 * @position: Position whose parent we need (at least 2)
 *
 * Return: Pointer to the parent node
 */
static heap_t *find_parent(heap_t *root, size_t position)
{
	size_t bit = 1;

	while (bit * 2 <= position)
		bit *= 2;

	/* after the first bit: 0 means go left, 1 means go right */
	for (bit /= 2; bit > 1; bit /= 2)
		root = (position & bit) ? root->right : root->left;

	return (root);
}

/**
 * heap_insert - Inserts a value in a Max Binary Heap
 * @root: Double pointer to the root node of the heap
 * @value: Value to store in the new node
 *
 * Return: Pointer to the node that holds the value, or NULL on failure
 */
heap_t *heap_insert(heap_t **root, int value)
{
	heap_t *node, *parent;
	size_t position;

	if (root == NULL)
		return (NULL);
	if (*root == NULL)
		return (*root = new_node(NULL, value));

	position = heap_size(*root) + 1;
	parent = find_parent(*root, position);
	node = new_node(parent, value);
	if (node == NULL)
		return (NULL);

	if (position % 2 == 0)
		parent->left = node;
	else
		parent->right = node;

	while (node->parent != NULL && node->n > node->parent->n)
	{
		node->n = node->parent->n;
		node = node->parent;
		node->n = value;
	}

	return (node);
}
