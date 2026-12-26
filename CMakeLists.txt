cmake_minimum_required(VERSION 3.12)

project(lapack_test VERSION 1.0.0)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/build)

set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)   # See below (1)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/cmake)

option(EXTRA_WARNING "build with warnings as errors" OFF)
option(BUILD_APP "build app" ON)
option(BUILD_TESTS "build tests" OFF)
option(BUILD_BENCHMARK "build benchmarks" OFF)
option(BUILD_SHARED "The handler as shared library" ON)

add_subdirectory(src)
if(BUILD_APP)
    add_subdirectory(app)
endif ()
