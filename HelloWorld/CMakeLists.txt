add_executable(HelloWorld)

add_subdirectory(src)

target_link_libraries(HelloWorld
    PRIVATE
    flangee77
)

equip_windows_app(HelloWorld)

copy_assets(HelloWorld)
