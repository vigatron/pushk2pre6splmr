cmake_minimum_required(VERSION 3.16)

project(pushk2pre6splmr VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Generated version header from project(... VERSION ...)
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/version.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/version_pushk2pre6splmr.h"
)

# External submodules (read only)
add_subdirectory(src/extmods/vhlibplatform)
add_subdirectory(src/extmods/vhlibargs)
add_subdirectory(src/extmods/vhlibfsys)

# Project sources: main + compact functional classes
file(GLOB_RECURSE PROJECT_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/mods/*.cpp"
)

add_executable(pushk2pre6splmr ${PROJECT_SOURCES})

target_include_directories(pushk2pre6splmr PRIVATE
    "${CMAKE_CURRENT_BINARY_DIR}/generated"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/mods/appargs"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/mods/splitarr"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/mods/splitter"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/mods/merger"
)

target_link_libraries(pushk2pre6splmr PRIVATE
    vhlib_platform
    vhlib_args
    vhlib_fsys
)