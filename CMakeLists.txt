cmake_minimum_required(VERSION 3.18)
project(speedboost)
set(CMAKE_CXX_STANDARD 20)

# Dobby = hooking library that BNM needs
set(DOBBY_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(DOBBY_BUILD_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory(Dobby EXCLUDE_FROM_ALL)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/Dobby/include)

add_subdirectory(BNM-Android EXCLUDE_FROM_ALL)
get_property(BNM_INCLUDE_DIRECTORIES TARGET BNM PROPERTY BNM_INCLUDE_DIRECTORIES)

add_library(speedboost SHARED speedboost.cpp)
target_include_directories(speedboost PUBLIC ${BNM_INCLUDE_DIRECTORIES})
target_link_libraries(speedboost PUBLIC BNM dobby_static log)
