cmake_minimum_required(VERSION 3.16)

project(TreeContainer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(TreeContainer STATIC
  cpp/TreeContainer.h cpp/TreeContainer.cpp
  cpp/TreeConfig.h
  cpp/TreeElement.h
  cpp/TreeExceptions.h
)

target_compile_definitions(TreeContainer PRIVATE TREECONTAINER_LIBRARY)
