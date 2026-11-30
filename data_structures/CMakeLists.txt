add_library(datastruct STATIC 
    src/linked_list.cpp 
    src/ds_alloc.cpp
    src/doubly_linked_list.cpp
    src/stack.cpp
    src/queue.cpp
    src/heap.cpp
    src/priority_queue.cpp
    src/binary_tree.cpp
    src/map.cpp
)

target_include_directories(datastruct PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
