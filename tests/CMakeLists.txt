find_package(Catch2 3 REQUIRED)
include(Catch)

add_executable(ohl_tests
    model/reading_test.cpp
    model/sensor_id_test.cpp
    model/status_test.cpp
    model/unit_test.cpp)

target_link_libraries(ohl_tests PRIVATE ohl::core Catch2::Catch2WithMain)

ohl_target_defaults(ohl_tests)

catch_discover_tests(ohl_tests DISCOVERY_MODE PRE_TEST)

if(TARGET ohl_cli)
    add_test(NAME cli.version COMMAND ohl_cli --version)
    set_tests_properties(cli.version PROPERTIES
        PASS_REGULAR_EXPRESSION "^ohl \\(OpenHardwareLens\\) ${PROJECT_VERSION}\n$")

    add_test(NAME cli.help COMMAND ohl_cli --help)
    set_tests_properties(cli.help PROPERTIES
        PASS_REGULAR_EXPRESSION "Usage: ohl")

    add_test(NAME cli.unknown_argument_fails COMMAND ohl_cli --bogus)
    set_tests_properties(cli.unknown_argument_fails PROPERTIES WILL_FAIL TRUE)

    add_test(NAME cli.no_arguments_fails COMMAND ohl_cli)
    set_tests_properties(cli.no_arguments_fails PROPERTIES WILL_FAIL TRUE)
endif()
