add_executable(ohl_cli main.cpp)

set_target_properties(ohl_cli PROPERTIES OUTPUT_NAME ohl)

target_link_libraries(ohl_cli PRIVATE ohl::core)

ohl_target_defaults(ohl_cli)

install(TARGETS ohl_cli RUNTIME DESTINATION bin)
