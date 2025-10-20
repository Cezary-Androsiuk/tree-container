cmake_minimum_required(VERSION 3.16)

project(TreeContainer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(TreeContainer STATIC
  cpp/TreeContainer.cpp cpp/TreeContainer.h
  cpp/TreeElement.h cpp/TreeElement.cpp
  cpp/Config.hpp
)

target_compile_definitions(TreeContainer PRIVATE TREECONTAINER_LIBRARY)
