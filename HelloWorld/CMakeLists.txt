add_executable(HelloWorld)

add_subdirectory(src)

target_link_libraries(HelloWorld
    PRIVATE
    flangee77
)

flangee77_equip_windows_app(HelloWorld)

flangee77_copy_assets(HelloWorld)
