add_executable(flangee77-tests)

add_subdirectory(src)

target_link_libraries(flangee77-tests
    PRIVATE
    flangee77
)

flangee77_equip_console_app(flangee77-tests)

flangee77_copy_assets(flangee77-tests)

add_test(NAME flangee77-tests
    COMMAND $<TARGET_FILE:flangee77-tests>
    # The tests load their assets relative to the working directory.
    WORKING_DIRECTORY $<TARGET_FILE_DIR:flangee77-tests>
)
