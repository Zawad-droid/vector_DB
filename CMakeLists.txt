cmake_minimum_required(VERSION 3.20)

project(CodeAtlas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD_EXTENSIONS OFF)

add_executable(codeatlas 
    src/main.cpp
    src/vectorIndex.cpp
)
target_include_directories(codeatlas PRIVATE include)

# Testing
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(vector_index_tests
    tests/vectorIndexTests.cpp
    src/vectorIndex.cpp
)

target_include_directories(vector_index_tests PRIVATE include)

target_link_libraries(
    vector_index_tests
    PRIVATE
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(vector_index_tests)