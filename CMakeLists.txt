cmake_minimum_required(VERSION 3.18)
project(speedboost)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

# git clone https://github.com/ByNetherdEveryone/BNM-Android   (next to this file)
add_subdirectory(BNM-Android)

add_library(speedboost SHARED speedboost.cpp)
target_link_libraries(speedboost BNM log)
