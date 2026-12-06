add_executable(tickbook_tests
    toolchain_test.cpp)
target_link_libraries(tickbook_tests PRIVATE tb_options Catch2::Catch2WithMain)
catch_discover_tests(tickbook_tests)
