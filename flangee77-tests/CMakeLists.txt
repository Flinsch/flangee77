add_executable(flangee77-tests)

add_subdirectory(src)

target_link_libraries(flangee77-tests
    PRIVATE
    flangee77
)

equip_console_app(flangee77-tests)

copy_assets(flangee77-tests)

add_test(NAME flangee77-tests
    COMMAND $<TARGET_FILE:flangee77-tests>
)
