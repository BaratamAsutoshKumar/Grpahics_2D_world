cmake_minimum_required(VERSION 3.5.0)
project(hello_world VERSION 1.0.0)

find_package(OpenGL REQUIRED)

add_executable(hello_world 
    src/config.h 
    src/main.cpp 
    src/glad.c
    src/triangle_mesh.h
    src/triangle_mesh.cpp
)

target_include_directories(hello_world PRIVATE dependencies)

target_link_directories(hello_world PRIVATE dependencies/lib)

target_link_libraries(hello_world glfw3 opengl32 gdi32 user32 shell32 OpenGL::GL)