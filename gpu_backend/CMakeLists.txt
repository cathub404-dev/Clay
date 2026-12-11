cmake_minimum_required(VERSION 3.16)
project(WoodMetalAPI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(woodmetal_api
    src/gpu.cpp
    src/api.cpp
    tests/main.cpp
)

target_include_directories(woodmetal_api PRIVATE include)
target_link_libraries(woodmetal_api PRIVATE dl)
