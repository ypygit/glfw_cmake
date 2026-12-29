cmake_minimum_required(VERSION 3.21)

set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 17)

project(vao)

include_directories(${CMAKE_SOURCE_DIR}/glad/include)

add_executable(${PROJECT_NAME}
               ${CMAKE_SOURCE_DIR}/glad/src/glad.c
               ${CMAKE_SOURCE_DIR}/shader_program.cpp
               ${CMAKE_SOURCE_DIR}/main.cpp
               ${SHADER_FILES})

target_link_libraries(${PROJECT_NAME} glfw)

file(GLOB GLSL_SOURCES CONFIGURE_DEPENDS
     "${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.glsl")

foreach(_glsl IN LISTS GLSL_SOURCES)
    get_filename_component(_glsl_name "${_glsl}" NAME)
    configure_file(
        "${_glsl}"
        "${CMAKE_CURRENT_BINARY_DIR}/shaders/${_glsl_name}"
        COPYONLY)
endforeach()

target_compile_definitions(${PROJECT_NAME} PRIVATE
    SHADER_DIR="${CMAKE_CURRENT_BINARY_DIR}/shaders")

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_14)