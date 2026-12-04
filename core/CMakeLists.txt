configure_file(
    include/ohl/version.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/ohl/version.hpp
    @ONLY)

add_library(ohl_core
    src/model/reading.cpp
    src/model/sensor_id.cpp
    src/model/status.cpp
    src/model/unit.cpp)

add_library(ohl::core ALIAS ohl_core)

target_include_directories(ohl_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>)

target_compile_features(ohl_core PUBLIC cxx_std_20)

ohl_target_defaults(ohl_core)
