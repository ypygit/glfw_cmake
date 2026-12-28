cmake_minimum_required(VERSION 3.21)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 11)

project(hello_triangle)

include_directories(${CMAKE_SOURCE_DIR}/glad/include)

add_executable(${PROJECT_NAME}
               ${CMAKE_SOURCE_DIR}/main.cpp
               ${CMAKE_SOURCE_DIR}/glad/src/glad.c)

target_link_libraries(${PROJECT_NAME} glfw)