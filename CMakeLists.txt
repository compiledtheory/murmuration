cmake_minimum_required(VERSION 3.16)
project(murmuration LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(murmuration
	src/main.cpp
	src/triangle.cpp
	src/flock.cpp
)
target_link_libraries(murmuration PRIVATE raylib)