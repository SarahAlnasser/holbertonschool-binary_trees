#include "binary_trees.h"

/**
 * binary_tree_sibling - Finds the sibling of a node
 * @node: Pointer to the node
 *
 * Return: Pointer to the sibling, or NULL if none exists
 */
binary_tree_t *binary_tree_sibling(binary_tree_t *node)
{
    binary_tree_t *parent;

    if (node == NULL || node->parent == NULL)
        return (NULL);

    parent = node->parent;

    if (parent->left == node)
        return (parent->right);

    if (parent->right == node)
        return (parent->left);

    return (NULL);
}
