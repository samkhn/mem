cmake_minimum_required(VERSION 3.5)

project(xmem LANGUAGES CXX)

set (CMAKE_CXX_STANDARD 17)
set (CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(slab INTERFACE include/slab.h)
target_include_directories(slab INTERFACE include/)

add_executable (slab_example example/slab_example.cc)
target_link_libraries (slab_example PRIVATE slab)
