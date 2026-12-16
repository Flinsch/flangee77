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

include(zlib)

target_link_libraries(flangee77
    PRIVATE
    ZLIB::ZLIB
)
