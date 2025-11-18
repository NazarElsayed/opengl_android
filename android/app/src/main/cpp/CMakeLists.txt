cmake_minimum_required(VERSION 3.5)
project(opengl_native)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_library(opengl_native SHARED)

target_sources(opengl_native PRIVATE
    native_entry.cpp
    opengl_context.cpp
    renderer.cpp
)

target_include_directories(opengl_native PUBLIC
    ${PROJECT_SOURCE_DIR}
)

target_link_libraries(opengl_native
    log
    android
    EGL
    GLESv3
)