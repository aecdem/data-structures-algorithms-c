#include <gtest/gtest.h>
#include "binary_search.h"


TEST(BinarySearch, SearchNormalTable)
{
    const size_t tab_size = 9;
    int t[tab_size] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    ptrdiff_t result = binary_search(t, tab_size, 3);

    EXPECT_EQ(result, 2);

    result = binary_search(t, tab_size, 9);

    EXPECT_EQ(result, 8);
}
