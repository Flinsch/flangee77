add_library(flangee77 STATIC)

add_subdirectory(src)

target_include_directories(flangee77
    PUBLIC
    src
)

if(WIN32)
    target_compile_definitions(flangee77
        PUBLIC
        WIN32_LEAN_AND_MEAN
        NOMINMAX
        UNICODE
        _UNICODE
    )
endif()

if(MSVC)
    target_compile_options(flangee77
        PUBLIC
        /utf-8
    )
endif()

if(NOT DEFINED ENV{ZLIB_DIR})
    message(FATAL_ERROR "ZLIB_DIR is not defined. Please set it in your environment.")
endif()

target_include_directories(flangee77
    PRIVATE
    $ENV{ZLIB_DIR}/include
)

target_link_libraries(flangee77
    PRIVATE
    $ENV{ZLIB_DIR}/lib/zlibwapi.lib
)

copy_assets_post_build(flangee77
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/assets ${CMAKE_CURRENT_BINARY_DIR}/assets
)
