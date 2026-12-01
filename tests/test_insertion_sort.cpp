#include <gtest/gtest.h>
#include "insertion_sort.h"


TEST(InsertionSort, SortNormalTable)
{
    const int tab_size = 9;
    int t[tab_size] = {8, 2, 4, 7, 1, 3, 9, 6, 5};
    int expected[tab_size] = {1, 2, 3, 4, 5, 6, 7, 8, 9}; 
    insertion_sort(t, tab_size);

    for(int i = 0; i < tab_size; i++)
    {
        EXPECT_EQ(t[i], expected[i]) << "index " << i;
    }
}
