add_library(flangee77 STATIC)
add_library(flangee77::flangee77 ALIAS flangee77)

add_subdirectory(src)

target_include_directories(flangee77
    PUBLIC
    src
)

# Public, so that a consuming project compiles the headers as C++20 too.
target_compile_features(flangee77
    PUBLIC
    cxx_std_20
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

include(${PROJECT_SOURCE_DIR}/cmake/zlib.cmake)

target_link_libraries(flangee77
    PRIVATE
    ZLIB::ZLIB
)
