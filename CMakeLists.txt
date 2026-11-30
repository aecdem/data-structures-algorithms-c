cmake_minimum_required(VERSION 3.16)
project(tp9 LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra)

enable_testing()

add_subdirectory(data_structures)
add_subdirectory(algorithms)
add_subdirectory(app)
add_subdirectory(tests)
