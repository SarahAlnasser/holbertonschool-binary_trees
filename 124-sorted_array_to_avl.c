#include "binary_trees.h"

/**
 * build_middle - Builds a tree by using the middle element as the root
 * @array: Pointer to the first element of the part to use
 * @size: Number of elements in the part
 * @parent: Pointer to the parent of the new node
 *
 * Return: Pointer to the root node of the part, or NULL on failure
 */
static avl_t *build_middle(int *array, size_t size, avl_t *parent)
{
	avl_t *node;
	size_t mid;

	if (size == 0)
		return (NULL);

	mid = (size - 1) / 2;
	node = binary_tree_node(parent, array[mid]);
	if (node == NULL)
		return (NULL);

	node->left = build_middle(array, mid, node);
	node->right = build_middle(array + mid + 1, size - mid - 1, node);

	return (node);
}

/**
 * sorted_array_to_avl - Builds an AVL tree from a sorted array
 * @array: Pointer to the first element of the array
 * @size: Number of elements in the array
 *
 * Return: Pointer to the root node of the AVL tree, or NULL on failure
 */
avl_t *sorted_array_to_avl(int *array, size_t size)
{
	if (array == NULL)
		return (NULL);

	return (build_middle(array, size, NULL));
}
