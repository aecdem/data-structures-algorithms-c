include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)

FetchContent_MakeAvailable(googletest)

add_executable(tests_datastruct
    test_linked_list.cpp
    test_doubly_linked_list.cpp
    test_stack.cpp
    test_queue.cpp
    test_heap.cpp
    test_priority_queue.cpp
    test_binary_tree.cpp
    test_map.cpp
)

target_link_libraries(tests_datastruct PRIVATE datastruct GTest::gtest_main)


add_executable(tests_algorithms
    test_quicksort.cpp
    test_insertion_sort.cpp
    test_binary_search.cpp
    test_linear_search.cpp
    test_bst_search.cpp
)

target_link_libraries(tests_algorithms PRIVATE algorithms GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests_datastruct PROPERTIES LABELS datastruct)
gtest_discover_tests(tests_algorithms PROPERTIES LABELS algorithms)