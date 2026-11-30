#include "map.h"
#include "ds_alloc.h"
#include <cstdlib>
#include <iostream>



static void destroy_nodes(MapNode* node)
{
    if (node == NULL) return;
    destroy_nodes(node->left);
    destroy_nodes(node->right);
    free(node);
}

static const MapNode* find_node(const Map* map, int key)
{
    const MapNode* current = map->root;
    while (current != NULL)
    {
        if (key == current->key) return current;
        current = (key < current->key) ? current->left : current->right;
    }
    return NULL;
}

static MapNode* remove_node(MapNode* node, int key, bool* removed)
{
    if (node == NULL) return NULL;

    if (key < node->key) { node->left = remove_node(node->left, key, removed); return node; }
    if (key > node->key) { node->right = remove_node(node->right, key, removed); return node; }

    if (node->left == NULL || node->right == NULL)
    {
        MapNode* child = (node->left != NULL) ? node->left : node->right;
        free(node);
        *removed = true;
        return child;
    }

    MapNode* successor = node->right;
    while (successor->left != NULL) successor = successor->left;
    node->key = successor->key;
    node->value = successor->value;
    node->right = remove_node(node->right, successor->key, removed);
    return node;
}

static void collect_keys(const MapNode* node, int* out, int capacity, int* count)
{
    if (node == NULL || *count >= capacity) return;
    collect_keys(node->left, out, capacity, count);
    if (*count < capacity) out[(*count)++] = node->key;
    collect_keys(node->right, out, capacity, count);
}

static void print_nodes(const MapNode* node, bool* first)
{
    if (node == NULL) return;
    print_nodes(node->left, first);
    std::cout << (*first ? "" : ", ") << node->key << ": " << node->value;
    *first = false;
    print_nodes(node->right, first);
}

// ---------- API publique ----------

Map* map_create()
{
    Map* map = (Map*)ds_malloc(sizeof(Map));
    if (map == NULL) return NULL;
    map->root = NULL;
    map->size = 0;
    return map;
}

void map_destroy(Map* map)
{
    if (map == NULL) return;
    destroy_nodes(map->root); //Bug if comment
    free(map);
}

bool map_put(Map* map, int key, int value)
{
    if (map == NULL) return false;

    MapNode** link = &map->root;
    while (*link != NULL)
    {
        if (key == (*link)->key)
        {
            (*link)->value = value;
            return true;
        }
        link = (key < (*link)->key) ? &(*link)->left : &(*link)->right;
    }

    MapNode* node = (MapNode*)ds_malloc(sizeof(MapNode));
    if (node == NULL) return false;
    node->key = key;
    node->value = value;
    node->left = NULL;
    node->right = NULL;

    *link = node;
    map->size++;
    return true;
}

bool map_get(const Map* map, int key, int* out)
{
    if (map == NULL || out == NULL) return false;
    const MapNode* node = find_node(map, key);
    if (node == NULL) return false;
    *out = node->value;
    return true;
}

bool map_contains(const Map* map, int key)
{
    if (map == NULL) return false;
    return find_node(map, key) != NULL;
}

bool map_remove(Map* map, int key)
{
    if (map == NULL) return false;
    bool removed = false;
    map->root = remove_node(map->root, key, &removed);
    if (removed) map->size--;
    return removed;
}

int map_size(const Map* map)
{
    if (map == NULL) return 0;
    return map->size;
}

bool map_is_empty(const Map* map)
{
    if (map == NULL) return true;
    return map->size == 0;
}

void map_clear(Map* map)
{
    if (map == NULL) return;
    destroy_nodes(map->root);
    map->root = NULL;
    map->size = 0;
}

int map_keys(const Map* map, int* out, int capacity)
{
    if (map == NULL || out == NULL || capacity <= 0) return 0;
    int count = 0;
    collect_keys(map->root, out, capacity, &count);
    return count;
}

void map_print(const Map* map)
{
    if (map == NULL) return;
    bool first = true;
    std::cout << "{";
    print_nodes(map->root, &first);
    std::cout << "}\n";
}
