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
 * heap_to_sorted_array - Converts a Max Binary Heap to a sorted array
 * @heap: Pointer to the root node of the heap, which is emptied
 * @size: Address where the size of the array is stored
 *
 * Return: Array sorted in descending order, or NULL on failure
 */
int *heap_to_sorted_array(heap_t *heap, size_t *size)
{
	int *array;
	size_t i;

	*size = heap_size(heap);
	if (heap == NULL)
		return (NULL);

	array = malloc(sizeof(int) * *size);
	if (array == NULL)
		return (NULL);

	for (i = 0; i < *size; i++)
		array[i] = heap_extract(&heap);

	return (array);
}
