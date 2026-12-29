cmake_minimum_required(VERSION 3.28)
project(pong LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(pong
    src/main.cpp 
    src/Game.cpp 
    src/Pong.cpp
)

target_include_directories(pong PRIVATE include)
target_link_libraries(pong PRIVATE SFML::Graphics SFML::Window SFML::System)
target_compile_options(pong PRIVATE -Wall -Wextra -Wpedantic)