cmake_minimum_required(VERSION 3.21)
project(base_framework LANGUAGES C CXX)

# https://github.com/g-truc/glm

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(TARGET_NAME ${PROJECT_NAME})

# 若 glfw 是通过 add_subdirectory/FetchContent 引入的，TARGET glfw 已存在，此行会自动跳过
if(NOT TARGET glfw)
  find_package(glfw3 CONFIG REQUIRED)
endif()

find_package(glm CONFIG REQUIRED)

add_executable(${TARGET_NAME}
    main.cpp
    shaderProgram.cpp
    stbimagewrap.cpp
    "${CMAKE_SOURCE_DIR}/glad/src/glad.c")

target_include_directories(${TARGET_NAME} PRIVATE
    "${CMAKE_SOURCE_DIR}"
    "${CMAKE_SOURCE_DIR}/glad/include")
target_link_libraries(${TARGET_NAME} PRIVATE glfw glm::glm)

set(ASSET_SRC "${CMAKE_CURRENT_SOURCE_DIR}/assets")
file(GLOB_RECURSE ASSET_FILES CONFIGURE_DEPENDS "${ASSET_SRC}/*")

# 1) 图片进 IDE 工程树，但不参与编译
if(ASSET_FILES)
  set_source_files_properties(${ASSET_FILES} PROPERTIES HEADER_FILE_ONLY TRUE)
  target_sources(${TARGET_NAME} PRIVATE ${ASSET_FILES})
  source_group(TREE "${ASSET_SRC}" PREFIX "assets" FILES ${ASSET_FILES})
endif()

# 2) 复制到 exe 目录（3.21 用 copy_directory）
add_custom_target(copy_assets ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${ASSET_SRC}" "$<TARGET_FILE_DIR:${TARGET_NAME}>/assets"
    DEPENDS ${ASSET_FILES}
    COMMENT "Sync assets for ${TARGET_NAME}")
add_dependencies(${TARGET_NAME} copy_assets)

# 3) VS 调试工作目录 = exe 目录
set_target_properties(${TARGET_NAME} PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:${TARGET_NAME}>")

# 4) 发布安装
install(TARGETS ${TARGET_NAME} RUNTIME DESTINATION bin)
install(DIRECTORY "${ASSET_SRC}/" DESTINATION bin/assets)
