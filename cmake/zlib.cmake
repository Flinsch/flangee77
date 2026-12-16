# Provides the target ZLIB::ZLIB for the flangee77 library to link against.
#
# By default, zlib is built from a pinned source release and linked statically,
# so neither an environment variable nor a DLL is needed. With the option
# FLANGEE77_FIND_SYSTEM_ZLIB, an installed zlib takes precedence if CMake finds
# one. This is the default except on Windows, where find_package may pick up an
# incompatible library (e.g., the MinGW build that comes with Strawberry Perl)
# or a DLL that the executables would then need at runtime.

if(WIN32)
    set(find_system_zlib_default OFF)
else()
    set(find_system_zlib_default ON)
endif()

option(FLANGEE77_FIND_SYSTEM_ZLIB
    "Prefer an installed zlib over building the pinned release from source"
    ${find_system_zlib_default}
)

if(FLANGEE77_FIND_SYSTEM_ZLIB)
    find_package(ZLIB QUIET)
endif()

if(NOT TARGET ZLIB::ZLIB)
    include(FetchContent)

    # SYSTEM makes the zlib headers system headers for compilers and
    # clang-tidy, so their warnings do not show up in flangee77 builds.
    FetchContent_Declare(zlib
        URL https://github.com/madler/zlib/releases/download/v1.4/zlib-1.4.tar.gz
        URL_HASH SHA256=02dd159783677a749c04adbdd02b55b8a2bcc7e054f51b76b549199a916ad584
        SYSTEM
        EXCLUDE_FROM_ALL
    )

    block()
        set(ZLIB_BUILD_SHARED OFF)
        set(ZLIB_BUILD_STATIC ON)
        set(ZLIB_BUILD_TESTING OFF)
        set(ZLIB_INSTALL OFF)
        FetchContent_MakeAvailable(zlib)
    endblock()

    add_library(ZLIB::ZLIB ALIAS zlibstatic)
endif()
