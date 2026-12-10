if(NOT DEFINED ENV{ZLIB_DIR})
    message(FATAL_ERROR "ZLIB_DIR is not defined. Please set it in your environment.")
endif()

include_directories(
    $ENV{ZLIB_DIR}/include
)

link_directories(
    $ENV{ZLIB_DIR}/lib
)

# Backend-specific libraries (Direct3D, XInput, etc.) are linked by XiaoLabs,
# depending on which backends are compiled in.
link_libraries(
    zlibwapi.lib
    Secur32.lib
)

add_compile_definitions(
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    UNICODE
    _UNICODE
)

if(MSVC)
    add_compile_options(/utf-8)
endif()

function(equip_windows_app target)
    add_dependencies(${target} flangee77)
    set_target_properties(${target} PROPERTIES WIN32_EXECUTABLE TRUE)
    if(MINGW)
        # Without this, MinGW looks for a narrow entry point instead of wWinMain.
        target_link_options(${target} PRIVATE -municode)
    endif()
endfunction()

function(equip_console_app target)
    add_dependencies(${target} flangee77)
endfunction()

function(copy_assets_post_build target)
    add_custom_command(TARGET ${target}
        POST_BUILD
        ${ARGN}
        COMMENT "Copying assets for ${target} ..."
    )
endfunction()
