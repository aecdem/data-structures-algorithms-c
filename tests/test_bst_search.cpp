#include <gtest/gtest.h>
#include "bst_search.h"

TEST(BstSearch, SearchNormalTree)
{
    BinaryTree* tree = bt_create();
    const int values[] = {5, 3, 8, 1, 4, 7, 9};
    for (int v : values)
        bt_insert(tree, v);

    const BTNode* result = bst_search(tree, 4);
    ASSERT_NE(result, nullptr);
    EXPECT_EQ(result->value, 4);

    EXPECT_EQ(bst_search(tree, 6), nullptr);

    bt_destroy(tree);
}
