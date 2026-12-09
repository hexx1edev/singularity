cmake_minimum_required(VERSION 3.12)

project(singularity)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(Vulkan REQUIRED)

file(GLOB_RECURSE SINGULARITY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)

add_library(singularity SHARED ${SINGULARITY_SOURCES})
target_include_directories(singularity PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_compile_features(singularity PUBLIC cxx_std_20)

target_link_libraries(singularity PUBLIC glfw)
target_link_libraries(singularity PUBLIC Vulkan::Vulkan)

add_subdirectory(demo)
