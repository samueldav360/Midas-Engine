cmake_minimum_required(VERSION 3.15)
project(MidasEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 REQUIRED)

add_library(glad STATIC
    vendor/glad/src/glad.c
)

target_include_directories(glad
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad/include
)

add_library(Engine STATIC
    Engine/src/Core/Application.cpp
    Engine/src/Core/Input.cpp
    Engine/src/Renderer/Animation.cpp
    Engine/src/Renderer/Camera2D.cpp
    Engine/src/Renderer/Renderer.cpp
    Engine/src/Renderer/Shader.cpp
    Engine/src/Renderer/Texture.cpp
    Engine/src/Scene/Entity.cpp
    Engine/src/Scene/Scene.cpp
)

target_include_directories(Engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Engine/include
        ${CMAKE_CURRENT_SOURCE_DIR}/vendor
        ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glad/include
)

target_link_libraries(Engine
    PUBLIC
        glfw
        glad
)

add_executable(PiedraPapelTijera
    Games/Sandbox/main.cpp
    Games/Sandbox/JuegoMukJjiPpa.h
    Games/Sandbox/inicio.h
)

target_link_libraries(PiedraPapelTijera PRIVATE Engine)