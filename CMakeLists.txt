cmake_minimum_required(VERSION 3.25)

project(OpenHardwareLens
    VERSION 0.0.1
    DESCRIPTION "Cross-platform, read-only hardware monitoring and diagnostics"
    HOMEPAGE_URL "https://github.com/Fabrizziouo/OpenHardwareLens"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(OHL_BUILD_CLI "Build the ohl command-line tool" ON)
option(OHL_BUILD_TESTS "Build the unit and CLI tests (requires Catch2)" ON)
option(OHL_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)
option(OHL_ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan (GCC/Clang only)" OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(OhlCompilerOptions)

if(OHL_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(core)

if(OHL_BUILD_CLI)
    add_subdirectory(apps/cli)
endif()

if(OHL_BUILD_TESTS)
    add_subdirectory(tests)
endif()
