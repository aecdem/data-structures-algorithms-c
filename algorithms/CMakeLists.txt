add_library(algorithms STATIC 
    src/quicksort.c 
    src/insertion_sort.c
    src/linear_search.c
    src/binary_search.c
    src/bst_search.c
)

target_include_directories(algorithms PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(algorithms PUBLIC datastruct)
