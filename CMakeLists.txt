
cmake_minimum_required(VERSION 3.10)

project(CSU44052_Project)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(main_window
    main_window.cpp
)

target_link_libraries(main_window
    OpenGL::GL
    glfw
)
