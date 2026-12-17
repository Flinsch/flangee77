
# Developing flangee77

This page describes how to set up a machine for working on the framework itself:
cloning the repository, setting up toolchain and IDE, configuring, building, running the tests, and using the analysis tools.
If you want to write a game (or any other program) on top of flangee77 instead, see [Using flangee77](using-flangee77.md).

---

## Prerequisites

At the moment, flangee77 builds on **Windows only**, with one of two toolchains:

- **MSVC** (Visual Studio 2022 or later, with the &ldquo;Desktop development with C++&rdquo; workload).
  This is the primary toolchain and the only one with the Direct3D 11 backend.
- **GCC via MinGW-w64** (e.g., the MinGW toolchain bundled with CLion).

In addition, you need:

- **CMake 3.29** or later and **Ninja** (both come with Visual Studio and CLion).
- **Python 3**, for the tools in `tools/`.
- **LLVM** (for Clang-Tidy), in the version the Clang-Tidy configuration is maintained for (see `EXPECTED_VERSION` in `tools/run-clang-tidy.py`).
  Other versions work too, but may know different checks.
- An internet connection when configuring for the first time: zlib is downloaded and built from a pinned release (see `cmake/zlib.cmake`).
  To use an installed zlib instead, set the CMake option `FLANGEE77_FIND_SYSTEM_ZLIB` to `ON`.

The code is C++20.

---

## Cloning

```sh
git clone https://github.com/Flinsch/flangee77.git
```

There are no submodules and no environment variables to set.

---

## Presets

`CMakePresets.json` provides configure presets that all use Ninja and write to `build/<preset>`:

| Preset | Toolchain | Build type |
|---|---|---|
| `msvc-x64-debug` | MSVC | Debug |
| `msvc-x64-release` | MSVC | Release |
| `gcc-x64-debug` | GCC (MinGW) | Debug |
| `gcc-x64-release` | GCC (MinGW) | Release |

All presets export a compilation database (`compile_commands.json`, needed by Clang-Tidy) and treat warnings as errors.
For presets of your own, use `CMakeUserPresets.json`, which is not under version control.

---

## IDE Setup

### Visual Studio

Open the repository folder (&ldquo;File&rdquo; > &ldquo;Open&rdquo; > &ldquo;Folder&rdquo;).
Visual Studio picks up `CMakePresets.json` and offers the presets in the configuration drop-down; choose one of the `msvc-*` presets.
Select `HelloWorld.exe` or `flangee77-tests.exe` as the startup item to run or debug it.
By default, Visual Studio runs it in the directory of the executable, which is where its assets are (see [Assets](#assets)).

### CLion

Open the repository folder.
Under &ldquo;Settings&rdquo; > &ldquo;Build, Execution, Deployment&rdquo; > &ldquo;CMake&rdquo;, enable the presets you want to use (the `gcc-*` presets for the MinGW toolchain).
For the `msvc-*` presets, set the toolchain of the profile to a Visual Studio toolchain.

If the **Working directory** in the **Run/Debug Configurations** of `HelloWorld` and `flangee77-tests` is left empty (the default), CLion starts the program in the build directory of its target.
With the presets, that is also the directory of the executable, where its assets are (see [Assets](#assets)).
If you set a working directory explicitly, it has to be the directory of the executable (e.g., `build/gcc-x64-debug/HelloWorld`).

---

## Configuring and Building

From the command line, MSVC needs the environment of a &ldquo;Developer PowerShell&rdquo; or &ldquo;Developer Command Prompt&rdquo; (or `vcvars64.bat`); for GCC, the MinGW `bin` directory must be on the `PATH`.

```sh
cmake --preset msvc-x64-debug
cmake --build build/msvc-x64-debug
```

This builds three targets:

- `flangee77`, the framework itself, as a static library.
- `flangee77-tests`, a console program with the unit tests.
- `HelloWorld`, a Windows program used as a demo and playground.

The options `FLANGEE77_BUILD_TESTS` and `FLANGEE77_BUILD_EXAMPLES` turn the latter two off.
They are on by default here and off when flangee77 is included in another project.

### Backends

Which backends are compiled in is decided by CMake options declared in `flangee77/src/XiaoLabs/CMakeLists.txt`:
`XL7_GRAPHICS_DIRECT3D11`, `XL7_GRAPHICS_DIRECT3D9`, `XL7_GRAPHICS_OPENGL`, `XL7_INPUT_RAWINPUT`, `XL7_INPUT_XINPUT`.
Each defaults to whether the platform and compiler support it, so usually there is nothing to set.
To leave a backend out, turn its option off (e.g., `-DXL7_GRAPHICS_DIRECT3D9=OFF`).
Which of the compiled-in backends is actually used is decided at runtime by the configuration.

### Assets

The library and the programs come with assets (shaders, fonts, images, etc.) in their `assets` directories.
On every build, the assets of the library, followed by those of the program, are copied into an `assets` directory next to the program's executable (see `flangee77_copy_assets` in `cmake/common.cmake`).
The code loads them relative to the working directory (`assets/...`), so a program has to be started in the directory of its executable.

---

## Running the Tests

```sh
ctest --test-dir build/msvc-x64-debug --output-on-failure
```

Alternatively, run `flangee77-tests.exe` directly (in its own directory, see above).

---

## Clang-Tidy

`tools/run-clang-tidy.py` runs Clang-Tidy in parallel on all translation units of a configured build directory, with the configuration in `.clang-tidy`.
It writes the deduplicated diagnostics to a log file (`clang-tidy-<timestamp>.log` in the repository root, ignored by Git) and prints a summary.

```sh
python tools/run-clang-tidy.py                         # everything, using build/msvc-x64-debug
python tools/run-clang-tidy.py -p build/gcc-x64-debug  # another build directory
python tools/run-clang-tidy.py CoreLabs/text           # only matching translation units (regular expressions)
python tools/run-clang-tidy.py --fix                   # apply the suggested fixes
```

Clang-Tidy is looked up via `--clang-tidy`, then the `CLANG_TIDY` environment variable, then the default LLVM installation, then the `PATH`.
See `--help` for the remaining options (e.g., `--changed-files`, as used by the CI).

---

## Include Check

`tools/check-includes.py` checks the include conventions around `CoreLabs/root.h`:
standard headers that `root.h` already provides are not included again, every file includes `root.h` at least transitively, and a file includes `root.h` directly only if it includes no other project header.
It needs no build directory.

```sh
python tools/check-includes.py        # report violations
python tools/check-includes.py --fix  # correct them in place (as far as possible)
```

---

## Continuous Integration

The workflows in `.github/workflows/` run on pushes to and pull requests against `main`:

- `cmake-multi-platform.yml` builds with MSVC (Release) and runs the tests.
- `clang-tidy.yml` runs Clang-Tidy (in the version mentioned above) on the translation units affected by the changes, and on everything nightly.
- `documentation.yml` generates the API reference with Doxygen and publishes it to GitHub Pages.

---

## Code Style

See the [Code Style Guide](code-style-guide.md).
