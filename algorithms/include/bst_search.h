#pragma once
#include "binary_tree.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Recherche target dans un ABR.
   Renvoie le noeud qui contient target, ou NULL si absent (ou tree NULL).
   Complexite : O(h), h = hauteur de l'arbre. */
const BTNode* bst_search(const BinaryTree* tree, int target);

#ifdef __cplusplus
}
#endif
