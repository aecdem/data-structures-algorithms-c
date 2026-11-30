#pragma once

struct MapNode
{
    int key;
    int value;
    MapNode* left;
    MapNode* right;
};

struct Map
{
    MapNode* root;
    int size;
};

Map* map_create();
void map_destroy(Map* map);

bool map_put(Map* map, int key, int value);
bool map_get(const Map* map, int key, int* out);
bool map_contains(const Map* map, int key);
bool map_remove(Map* map, int key);

int  map_size(const Map* map);
bool map_is_empty(const Map* map);
void map_clear(Map* map);

int  map_keys(const Map* map, int* out, int capacity);
void map_print(const Map* map);