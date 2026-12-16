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

function(copy_assets_post_build target)
    add_custom_command(TARGET ${target}
        POST_BUILD
        ${ARGN}
        COMMENT "Copying assets for ${target} ..."
    )
endfunction()
