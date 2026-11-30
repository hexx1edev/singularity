cmake_minimum_required(VERSION 3.12)

project(singularity LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)

option(SINGULARITY_BUILD_STATIC "Build singularity as a static library" OFF)
option(SINGULARITY_BUILD_DEMO "Build the singularity demo" ON)

file(GLOB_RECURSE SINGULARITY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)

if(SINGULARITY_BUILD_STATIC)
    set(SINGULARITY_LIBRARY_TYPE STATIC)
else()
    set(SINGULARITY_LIBRARY_TYPE SHARED)
endif()

add_library(singularity ${SINGULARITY_LIBRARY_TYPE} ${SINGULARITY_SOURCES})
target_include_directories(singularity PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_compile_features(singularity PUBLIC cxx_std_20)

target_link_libraries(singularity PUBLIC glfw)

if(SINGULARITY_BUILD_DEMO)
    add_subdirectory(demo)
endif()
