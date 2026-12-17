
# Using flangee77

This page describes how to set up a project of your own (a game or any other program) that uses flangee77.
If you want to work on the framework itself instead, see [Developing flangee77](developing-flangee77.md).

---

## What You Get

- The CMake target `flangee77` (also available as `flangee77::flangee77`), a static library.
  Linking against it brings along everything your code needs to compile against the framework:
  the include directory, C++20, and the compile definitions (Windows macros, enabled backends).
- The framework's assets (shaders, fonts, images, etc.), which your program loads at runtime.
- A few CMake helper functions (see [Your CMakeLists.txt](#your-cmakeliststxt)).

Like the framework itself, your project currently has to target **Windows**, built with MSVC or GCC (MinGW).
See [Developing flangee77](developing-flangee77.md#prerequisites) for the toolchain.

---

## Including flangee77

flangee77 is included as source and built as part of your project, either via `add_subdirectory` or via `FetchContent`.
Installing it as a package (`find_package`) is not supported.

When included, only the library is built: the tests and HelloWorld are left out (see the options `FLANGEE77_BUILD_TESTS` and `FLANGEE77_BUILD_EXAMPLES`).

### Via `add_subdirectory` (e.g., as Git Submodule)

```sh
git submodule add https://github.com/Flinsch/flangee77.git external/flangee77
```

```cmake
add_subdirectory(external/flangee77)
```

Instead of a submodule, any other copy of the repository works too.

### Via `FetchContent`

```cmake
include(FetchContent)
FetchContent_Declare(flangee77
    GIT_REPOSITORY https://github.com/Flinsch/flangee77.git
    GIT_TAG <commit>
)
FetchContent_MakeAvailable(flangee77)
```

There are no tagged releases yet, so pin a specific commit: the framework is not stable and may change at any time.

---

## Your CMakeLists.txt

A minimal project, assuming flangee77 as a submodule in `external/flangee77`:

```cmake
cmake_minimum_required(VERSION 3.29)

project(MyGame LANGUAGES CXX)

add_subdirectory(external/flangee77)

add_executable(MyGame)

target_sources(MyGame
    PRIVATE
    src/main.cpp
)

target_link_libraries(MyGame
    PRIVATE
    flangee77::flangee77
)

flangee77_equip_windows_app(MyGame)

flangee77_copy_assets(MyGame)
```

The helper functions become available once flangee77 has been included (they are defined in `cmake/common.cmake`):

- `flangee77_equip_windows_app(target)` makes the target a Windows program (with `wWinMain` as entry point, also for MinGW).
- `flangee77_equip_console_app(target)` is the counterpart for console programs (currently doing nothing).
- `flangee77_copy_assets(target)` copies the assets on every build (see [Assets](#assets)).

### Presets

The presets of flangee77 do not apply to your project.
A starting point for a `CMakePresets.json` of your own, in the style of flangee77's:

```json
{
  "version": 3,
  "configurePresets": [
    {
      "name": "msvc-x64-debug",
      "generator": "Ninja",
      "binaryDir": "${sourceDir}/build/${presetName}",
      "cacheVariables": {
        "CMAKE_CXX_COMPILER": "cl.exe",
        "CMAKE_BUILD_TYPE": "Debug",
        "CMAKE_EXPORT_COMPILE_COMMANDS": "ON",
        "CMAKE_CXX_SCAN_FOR_MODULES": "OFF"
      },
      "architecture": { "value": "x64", "strategy": "external" },
      "toolset": { "value": "host=x64", "strategy": "external" }
    }
  ]
}
```

`CMAKE_CXX_SCAN_FOR_MODULES` is worth turning off: flangee77 does not use C++20 modules, and otherwise CMake scans all of its source files for them, which costs build time.

### Backends

Which backends are compiled in is decided by the CMake options `XL7_GRAPHICS_DIRECT3D11`, `XL7_GRAPHICS_DIRECT3D9`, `XL7_GRAPHICS_OPENGL`, `XL7_INPUT_RAWINPUT`, and `XL7_INPUT_XINPUT`.
Each defaults to whether the platform and compiler support it.
To leave a backend out, turn its option off, either on the command line or in a preset (`-DXL7_GRAPHICS_DIRECT3D9=OFF`), or in your `CMakeLists.txt` before including flangee77:

```cmake
set(XL7_GRAPHICS_DIRECT3D9 OFF CACHE BOOL "")
```

---

## Assets

Put the assets of your program into an `assets` directory next to the `CMakeLists.txt` that calls `flangee77_copy_assets`:

```
MyGame/
    assets/
    external/flangee77/
    src/
        main.cpp
    CMakeLists.txt
```

On every build, the assets of flangee77, followed by yours, are copied into an `assets` directory next to your executable.
Only changed files are copied, and your files take precedence, so a file of yours replaces a framework file of the same name and path.

The framework loads its assets relative to the **working directory** (`assets/...`), so your program has to be started in the directory of its executable.
Visual Studio and CLion both do this by default, as long as the executable ends up in the build directory of its target (as with Ninja and no custom output directory).
If you set a working directory explicitly, it has to be the directory of the executable.

---

## The Program

A program derives from `pl7::Application` and overrides the hooks it needs (see `ProgLabs/Application.h`).
In the minimal project above, everything goes into `src/main.cpp`, its only source file: the application class and the entry point.

```cpp
#include <ProgLabs/Application.h>

#include <windows.h>

#include <cstdlib>
#include <memory>

class MyGame
    : public pl7::Application
{
public:
    MyGame(int argc, wchar_t* argv[])
        : pl7::Application({argc, argv})
    {
    }

private:
    bool _pre_init_impl(xl7::Config& config) override { return true; } // Adjust the configuration.
    bool _post_init_impl() override { return true; } // Create resources.
    bool _shutdown_impl() override { return true; } // Release resources.
    void _move_impl() override {} // Update the game state.
    void _render_impl() override {} // Draw.
};

int APIENTRY wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int)
{
    auto game = std::make_unique<MyGame>(__argc, __wargv);
    game->run();
    return game->get_exit_code();
}
```

For a complete example, see [HelloWorld](../HelloWorld):
`src/HelloWorld.cpp` contains the entry point, `src/MyApp.h` and `src/MyApp.cpp` the application, and `assets` its own assets.
Its `CMakeLists.txt` looks like the one above, except that it links against `flangee77` directly, as it is part of the repository.
