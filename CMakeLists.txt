
cmake_minimum_required(VERSION 3.10)

project(OpenGLProject LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenGL
find_package(OpenGL REQUIRED)

# Find GLFW
find_package(glfw3 REQUIRED)

# Find GLM
find_package(glm REQUIRED)

# Create GLAD library
add_library(glad STATIC
    include/glad/src/gl.c
)

target_include_directories(glad PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include/glad/include
)

# Create executable
add_executable(main
    main_window.cpp
    tree/tree.cpp
    tree_face/tree_face.cpp
    shaders/shader.cpp
)

# Include project directories
target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# Link libraries
target_link_libraries(main PRIVATE
    glad
    glfw
    OpenGL::GL
    glm::glm
    ${CMAKE_DL_LIBS}
)
