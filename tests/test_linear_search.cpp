#include <gtest/gtest.h>
#include "linear_search.h"


TEST(LinearSearch, SearchNormalTable)
{
    const size_t tab_size = 9;
    int t[tab_size] = {8, 2, 4, 7, 1, 3, 9, 6, 5};

    ptrdiff_t result = linear_search(t, tab_size, 3);

    EXPECT_EQ(result, 5);
}
