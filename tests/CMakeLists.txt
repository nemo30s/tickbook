add_executable(tickbook_tests
    toolchain_test.cpp
    types_test.cpp
    order_test.cpp)
target_link_libraries(tickbook_tests PRIVATE tb_options Catch2::Catch2WithMain tickbook)
catch_discover_tests(tickbook_tests)
