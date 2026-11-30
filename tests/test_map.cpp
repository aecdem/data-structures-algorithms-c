#include <gtest/gtest.h>
#include "map.h"
#include <cstdlib>
#include "ds_alloc.h"

static int CheckKeys(const MapNode* node, long low, long high)
{
    if (node == nullptr) return 0;
    EXPECT_GT(node->key, low);
    EXPECT_LT(node->key, high);
    return 1 + CheckKeys(node->left, low, node->key) + CheckKeys(node->right, node->key, high);
}

static void ExpectValidMap(const Map* map)
{
    EXPECT_EQ(CheckKeys(map->root, -2147483649L, 2147483648L), map->size);
}

TEST(Map, CreateReturnEmptyMap)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);

    EXPECT_EQ(map->root, nullptr);
    EXPECT_TRUE(map_is_empty(map));
    EXPECT_EQ(map_size(map), 0);

    map_destroy(map);
}

TEST(Map, CreateMallocFails)
{
    ds_malloc_fail_after(0);
    EXPECT_EQ(map_create(), nullptr);
    ds_malloc_reset();
}

TEST(Map, DestroyNullDoesNothing)
{
    map_destroy(NULL);
    SUCCEED();
}

TEST(Map, PutAndGet)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);

    EXPECT_TRUE(map_put(map, 50, 500));
    EXPECT_TRUE(map_put(map, 30, 300));
    EXPECT_TRUE(map_put(map, 70, 700));

    int value = 0;
    EXPECT_TRUE(map_get(map, 30, &value)); EXPECT_EQ(value, 300);
    EXPECT_TRUE(map_get(map, 50, &value)); EXPECT_EQ(value, 500);
    EXPECT_TRUE(map_get(map, 70, &value)); EXPECT_EQ(value, 700);
    EXPECT_EQ(map_size(map), 3);
    ExpectValidMap(map);

    map_destroy(map);
}

TEST(Map, PutExistingKeyUpdatesValue)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);

    EXPECT_TRUE(map_put(map, 1, 10));
    EXPECT_TRUE(map_put(map, 1, 99));

    int value = 0;
    EXPECT_TRUE(map_get(map, 1, &value));
    EXPECT_EQ(value, 99);
    EXPECT_EQ(map_size(map), 1);

    map_destroy(map);
}

TEST(Map, GetAbsentKey)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);
    EXPECT_TRUE(map_put(map, 1, 10));

    int value = -1;
    EXPECT_FALSE(map_get(map, 2, &value));
    EXPECT_EQ(value, -1);
    EXPECT_FALSE(map_contains(map, 2));
    EXPECT_TRUE(map_contains(map, 1));
    EXPECT_FALSE(map_get(map, 1, NULL));

    map_destroy(map);
}

TEST(Map, KeysAreSorted)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);

    int keys[] = {40, 10, 90, 25, 70, 5};
    for (int k : keys) ASSERT_TRUE(map_put(map, k, k * 10));

    int out[6];
    ASSERT_EQ(map_keys(map, out, 6), 6);
    int expected[] = {5, 10, 25, 40, 70, 90};
    for (int i = 0; i < 6; i++) EXPECT_EQ(out[i], expected[i]);

    int small[2];
    EXPECT_EQ(map_keys(map, small, 2), 2);
    EXPECT_EQ(small[1], 10);

    map_destroy(map);
}

TEST(Map, RemoveLeafOneChildTwoChildren)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);


    int keys[] = {50, 30, 70, 20, 40, 80};
    for (int k : keys) ASSERT_TRUE(map_put(map, k, k + 1));

    EXPECT_TRUE(map_remove(map, 20));
    EXPECT_FALSE(map_contains(map, 20));
    ExpectValidMap(map);

    EXPECT_TRUE(map_remove(map, 70));
    EXPECT_EQ(map->root->right->key, 80);
    ExpectValidMap(map);

    EXPECT_TRUE(map_remove(map, 50));
    EXPECT_EQ(map->root->key, 80);
    int value = 0;
    EXPECT_TRUE(map_get(map, 80, &value));
    EXPECT_EQ(value, 81);
    EXPECT_EQ(map_size(map), 3);
    ExpectValidMap(map);

    map_destroy(map);
}

TEST(Map, RemoveAbsentKey)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);
    EXPECT_TRUE(map_put(map, 1, 10));

    EXPECT_FALSE(map_remove(map, 2));
    EXPECT_TRUE(map_remove(map, 1));
    EXPECT_FALSE(map_remove(map, 1));
    EXPECT_TRUE(map_is_empty(map));
    EXPECT_EQ(map->root, nullptr);

    map_destroy(map);
}

TEST(Map, PutMallocFails)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);
    EXPECT_TRUE(map_put(map, 1, 10));

    ds_malloc_fail_after(0);
    EXPECT_FALSE(map_put(map, 2, 20));
    EXPECT_TRUE(map_put(map, 1, 11));
    ds_malloc_reset();

    EXPECT_EQ(map_size(map), 1);
    EXPECT_FALSE(map_contains(map, 2));
    int value = 0;
    EXPECT_TRUE(map_get(map, 1, &value));
    EXPECT_EQ(value, 11);
    EXPECT_TRUE(map_put(map, 2, 20));

    map_destroy(map);
}

TEST(Map, OperationsOnNull)
{
    int value = 0, out[1];
    EXPECT_FALSE(map_put(NULL, 1, 1));
    EXPECT_FALSE(map_get(NULL, 1, &value));
    EXPECT_FALSE(map_contains(NULL, 1));
    EXPECT_FALSE(map_remove(NULL, 1));
    EXPECT_EQ(map_size(NULL), 0);
    EXPECT_TRUE(map_is_empty(NULL));
    EXPECT_EQ(map_keys(NULL, out, 1), 0);
    map_clear(NULL);
}

TEST(Map, ClearThenReuse)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);

    for (int k = 0; k < 10; k++) ASSERT_TRUE(map_put(map, k, k));
    map_clear(map);
    EXPECT_TRUE(map_is_empty(map));
    EXPECT_EQ(map->root, nullptr);

    EXPECT_TRUE(map_put(map, 3, 30));
    int value = 0;
    EXPECT_TRUE(map_get(map, 3, &value));
    EXPECT_EQ(value, 30);
    EXPECT_EQ(map_size(map), 1);

    map_destroy(map);
}

TEST(Map, StressRandomOperations)
{
    Map* map = map_create();
    ASSERT_NE(map, nullptr);


    bool present[1000] = {false};
    int values[1000] = {0};
    int count = 0;

    srand(42);
    for (int i = 0; i < 10000; i++)
    {
        int op = rand() % 3;
        int key = rand() % 1000;
        int value = rand();

        if (op == 0)
        {
            ASSERT_TRUE(map_put(map, key, value));
            if (!present[key]) { present[key] = true; count++; }
            values[key] = value;
        }
        else if (op == 1)
        {
            ASSERT_EQ(map_remove(map, key), present[key]);
            if (present[key]) { present[key] = false; count--; }
        }
        else
        {
            int out = -1;
            ASSERT_EQ(map_get(map, key, &out), present[key]);
            if (present[key]) { ASSERT_EQ(out, values[key]); }
        }
    }

    EXPECT_EQ(map_size(map), count);
    ExpectValidMap(map);

    for (int k = 0; k < 1000; k++)
    {
        int out = -1;
        ASSERT_EQ(map_get(map, k, &out), present[k]);
        if (present[k]) { EXPECT_EQ(out, values[k]); }
    }

    map_clear(map);
    EXPECT_TRUE(map_is_empty(map));

    map_destroy(map);
}
