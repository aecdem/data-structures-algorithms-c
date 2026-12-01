#pragma once
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BTNode
{
    int value;
    struct BTNode* left;
    struct BTNode* right;
} BTNode;

typedef struct BinaryTree
{
    BTNode* root;
    int size;
} BinaryTree;

BinaryTree* bt_create(void);
void bt_destroy(BinaryTree* tree);


bool bt_insert(BinaryTree* tree, int value);
bool bt_contains(const BinaryTree* tree, int value);
bool bt_remove(BinaryTree* tree, int value);
bool bt_min(const BinaryTree* tree, int* out);
bool bt_max(const BinaryTree* tree, int* out);

int  bt_size(const BinaryTree* tree);
int  bt_height(const BinaryTree* tree);
bool bt_is_empty(const BinaryTree* tree);
void bt_clear(BinaryTree* tree);


int bt_inorder(const BinaryTree* tree, int* out, int capacity);
int bt_preorder(const BinaryTree* tree, int* out, int capacity);
int bt_postorder(const BinaryTree* tree, int* out, int capacity);

void bt_print_inorder(const BinaryTree* tree);

#ifdef __cplusplus
}
#endif
