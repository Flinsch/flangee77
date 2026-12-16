cmake_minimum_required(VERSION 3.29)

project(flangee77 LANGUAGES CXX)

# When flangee77 is included in another project (e.g., via add_subdirectory or
# FetchContent), only the library is built by default.
option(FLANGEE77_BUILD_TESTS "Build the flangee77 tests" ${PROJECT_IS_TOP_LEVEL})
option(FLANGEE77_BUILD_EXAMPLES "Build the flangee77 example programs (HelloWorld)" ${PROJECT_IS_TOP_LEVEL})

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Included by path rather than via the module path, so that files of the same
# name in a consuming project cannot take their place.
include(${PROJECT_SOURCE_DIR}/cmake/common.cmake)

add_subdirectory(flangee77)

if(FLANGEE77_BUILD_TESTS)
    enable_testing()
    add_subdirectory(flangee77-tests)
endif()

if(FLANGEE77_BUILD_EXAMPLES)
    add_subdirectory(HelloWorld)
endif()
