// Phase 0 check: the build really compiles as C++20. Replaced by real tests as the book grows.
#include <catch2/catch_test_macros.hpp>

TEST_CASE("the build uses C++20 or newer") {
    STATIC_REQUIRE(__cplusplus >= 202002L);
}
