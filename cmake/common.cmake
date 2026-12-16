function(equip_windows_app target)
    set_target_properties(${target} PROPERTIES WIN32_EXECUTABLE TRUE)
    if(MINGW)
        # Without this, MinGW looks for a narrow entry point instead of wWinMain.
        target_link_options(${target} PRIVATE -municode)
    endif()
endfunction()

function(equip_console_app target)
    # Nothing to do for now. Kept as the counterpart of equip_windows_app.
endfunction()

# Copies the assets of the flangee77 library, followed by those of the given
# target, into the target's assets directory. This runs on every build of the
# target, not just when it relinks, so changes to assets alone get copied too.
# Only changed files are copied, and the target's own files take precedence.
function(copy_assets target)
    set(library_assets $<TARGET_PROPERTY:flangee77,SOURCE_DIR>/assets)
    set(destination ${CMAKE_CURRENT_BINARY_DIR}/assets)

    set(commands
        COMMAND ${CMAKE_COMMAND} -E copy_if_different $ENV{ZLIB_DIR}/bin/zlibwapi.dll ${CMAKE_CURRENT_BINARY_DIR}
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different ${library_assets}/XiaoLabs ${destination}
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different ${library_assets}/FaceLabs ${destination}
    )
    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/assets)
        list(APPEND commands
            COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different ${CMAKE_CURRENT_SOURCE_DIR}/assets ${destination}
        )
    endif()

    add_custom_target(${target}-assets
        ${commands}
        COMMENT "Copying assets for ${target} ..."
        VERBATIM
    )
    add_dependencies(${target} ${target}-assets)
endfunction()
