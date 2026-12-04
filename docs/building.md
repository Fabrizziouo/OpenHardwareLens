# Building OpenHardwareLens

## Requirements

| | Windows | Linux |
|---|---|---|
| Compiler | MSVC 19.44 (Visual Studio 2022 17.14) | GCC 13 or Clang 18 (as on Ubuntu 24.04) |
| CMake | 3.25+ (bundled with Visual Studio) | 3.25+ |
| Generator | Ninja (bundled with Visual Studio) | Ninja |
| Dependencies | vcpkg (bundled with Visual Studio) | vcpkg, with `VCPKG_ROOT` set |

The compiler versions above are the ones the project is built and tested with. Older
compilers with full C++20 support, including `<format>`, may work but are not tested.

Dependencies are declared in [`vcpkg.json`](../vcpkg.json) and pinned through its
`builtin-baseline`. Today the only dependency is Catch2, used by the tests.

## Windows

Install Visual Studio 2022 or the *Build Tools for Visual Studio 2022* with the
**Desktop development with C++** workload. It includes MSVC, CMake, Ninja and vcpkg.

From any PowerShell window in the repository root:

```powershell
.\scripts\build.ps1                               # Debug: configure, build, test
.\scripts\build.ps1 -Preset win-msvc-x64-release  # Release
.\scripts\build.ps1 -SkipTests
```

The script finds Visual Studio with `vswhere`, loads the x64 developer environment and runs
the CMake presets. If you prefer, open an *x64 Native Tools Command Prompt* and run the
presets yourself:

```bat
cmake --preset win-msvc-x64-debug
cmake --build --preset win-msvc-x64-debug
ctest --preset win-msvc-x64-debug
```

The first configure downloads and builds the dependencies, which takes a minute or two.

## Linux

```sh
git clone https://github.com/microsoft/vcpkg "$HOME/vcpkg"
"$HOME/vcpkg/bootstrap-vcpkg.sh" -disableMetrics
export VCPKG_ROOT="$HOME/vcpkg"

cmake --preset linux-gcc-debug       # or linux-clang-debug, linux-gcc-release
cmake --build --preset linux-gcc-debug
ctest --preset linux-gcc-debug
```

Debug presets on Linux build with AddressSanitizer and UndefinedBehaviorSanitizer.

## Presets

| Preset | Compiler | Build type | Notes |
|---|---|---|---|
| `win-msvc-x64-debug` | MSVC | Debug | |
| `win-msvc-x64-release` | MSVC | Release | |
| `linux-gcc-debug` | GCC | Debug | ASan + UBSan |
| `linux-gcc-release` | GCC | Release | |
| `linux-clang-debug` | Clang | Debug | ASan + UBSan |

Build trees go to `build/<preset>/`.

## CMake options

| Option | Default | Meaning |
|---|---|---|
| `OHL_BUILD_CLI` | `ON` | Build the `ohl` command-line tool |
| `OHL_BUILD_TESTS` | `ON` | Build unit and CLI tests (needs the vcpkg `tests` feature) |
| `OHL_WARNINGS_AS_ERRORS` | `ON` | `/WX` or `-Werror` |
| `OHL_ENABLE_SANITIZERS` | `OFF` | ASan + UBSan on GCC/Clang |

## Formatting and static analysis

CI enforces `clang-format` **19.1.5** and `clang-tidy` with the repository's
[`.clang-format`](../.clang-format) and [`.clang-tidy`](../.clang-tidy). Visual Studio ships
LLVM tools under `VC\Tools\Llvm\x64\bin`. Anywhere else, `pip install clang-format==19.1.5`
gives the exact formatter CI uses.

```sh
clang-format -i $(git ls-files '*.cpp' '*.hpp')
clang-tidy -p build/<preset> core/src/model/*.cpp apps/cli/*.cpp
```
