cmake_minimum_required(VERSION 3.16)

project(TZE LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 REQUIRED CONFIG)
find_package(GLEW REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(TZE
    Engine/Core/Main.cpp
    Engine/Core/Engine.cpp
    Engine/Core/Time.cpp
    Engine/Math/Vector2.cpp
    Engine/Math/Vector3.cpp
    Engine/Math/Matrix4.cpp
    Engine/Game/Player.cpp
    Engine/Math/Vector4.cpp
    Engine/Scene/Transform.cpp
    Engine/Math/Quaternion.cpp
    Engine/Platform/Platform.cpp
    Engine/Graphics/Renderer.cpp
    Engine/Graphics/Triangle.cpp
)

target_link_libraries(TZE PRIVATE
    SDL3::SDL3
    GLEW::GLEW
    OpenGL::GL
)