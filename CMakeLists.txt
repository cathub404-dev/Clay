cmake_minimum_required(VERSION 3.18)

project(WoodMetal
    VERSION 0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(woodmetal STATIC
    src/core/device.cpp
    src/memory/buffer.cpp
    src/memory/texture.cpp
    src/shaders/shader.cpp
    src/commands/pipeline.cpp
    src/commands/command.cpp
)

target_include_directories(woodmetal
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(woodmetal PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_executable(woodmetal_test tests/main.cpp)
target_link_libraries(woodmetal_test PRIVATE woodmetal)
