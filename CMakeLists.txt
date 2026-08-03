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