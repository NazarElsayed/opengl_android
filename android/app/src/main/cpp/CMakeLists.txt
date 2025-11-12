cmake_minimum_required(VERSION 3.5)
project(opengl_native)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_library(opengl_native SHARED
    entry.cpp
)

find_library(log-lib log)

target_link_libraries(opengl_native
    ${log-lib}
)