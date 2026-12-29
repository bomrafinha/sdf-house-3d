cmake_minimum_required(VERSION 3.16)
project(sdf-house-3d LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm QUIET)

add_executable(sdf-house-3d
    src/main.cpp
    src/ShaderProgram.cpp
    src/Texture.cpp
    src/stb_image.cpp
)

target_include_directories(sdf-house-3d PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(sdf-house-3d PRIVATE
    OpenGL::GL
    GLEW::GLEW
    glfw
)

if(TARGET glm::glm)
    target_link_libraries(sdf-house-3d PRIVATE glm::glm)
endif()

if(MSVC)
    target_compile_options(sdf-house-3d PRIVATE /W4 /utf-8)
else()
    target_compile_options(sdf-house-3d PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Copy runtime assets next to the executable so it runs from any directory
add_custom_command(TARGET sdf-house-3d POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:sdf-house-3d>/shaders"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:sdf-house-3d>/resources"
    COMMENT "Copying shaders and resources next to sdf-house-3d executable"
)
