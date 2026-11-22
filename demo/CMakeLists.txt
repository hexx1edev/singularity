file(GLOB_RECURSE SINGULARITY_DEMO_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.hpp"
)

add_executable(demo ${SINGULARITY_DEMO_SOURCES})
target_include_directories(demo PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_link_libraries(demo PRIVATE singularity)
target_compile_features(demo PRIVATE cxx_std_20)
