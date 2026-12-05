qt_add_executable(test_menu_parser test_menu_parser.cpp)
target_link_libraries(test_menu_parser PRIVATE commandmenucore Qt6::Test)
add_test(NAME test_menu_parser COMMAND test_menu_parser)

qt_add_executable(test_providers_logic test_providers_logic.cpp)
target_link_libraries(test_providers_logic PRIVATE commandmenucore Qt6::Test)
add_test(NAME test_providers_logic COMMAND test_providers_logic)

qt_add_executable(test_qml_contracts test_qml_contracts.cpp)
target_link_libraries(test_qml_contracts PRIVATE commandmenucore Qt6::Test)
target_compile_definitions(test_qml_contracts PRIVATE SOURCE_DIR="${CMAKE_SOURCE_DIR}")
add_test(NAME test_qml_contracts COMMAND test_qml_contracts)
