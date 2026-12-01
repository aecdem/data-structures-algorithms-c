#include "bst_search.h"
#include <stddef.h>

const BTNode* bst_search(const BinaryTree* tree, int target)
{
    if (tree == NULL)
        return NULL;

    const BTNode* current = tree->root;
    while (current != NULL)
    {
        if (target == current->value)
            return current;
        else if (target < current->value)
            current = current->left;
        else
            current = current->right;
    }
    return NULL;
}
