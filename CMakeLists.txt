cmake_minimum_required(VERSION 3.20)
project(connectfour LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR})
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Render/Render.cpp
    src/Render/RenderInputs.cpp
    src/Render/RenderUtils.cpp
    src/Render/RenderException.cpp
    src/Render/Shaders/Shaders.cpp
    src/Render/Shaders/ShadersException.cpp
    glad/src/glad.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
    include
    glad/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
