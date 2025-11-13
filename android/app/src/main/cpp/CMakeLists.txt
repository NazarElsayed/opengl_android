cmake_minimum_required(VERSION 3.5)
project(opengl_native)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

include_directories(
    ${PROJECT_SOURCE_DIR}
)

add_library(opengl_native SHARED
    entry.cpp
    OpenGLContext.cpp
)

target_link_libraries(opengl_native
    log
    android
    EGL
    GLESv3
)