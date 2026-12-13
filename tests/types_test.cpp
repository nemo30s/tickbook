#include <catch2/catch_test_macros.hpp>
#include <cstdint>
#include <tickbook/types.hpp>
#include <type_traits>

TEST_CASE("Price is std::int64_t") {
    STATIC_REQUIRE(std::is_same_v<tickbook::Price, std::int64_t>);
}

TEST_CASE("Buy and Sell are different") {
    STATIC_REQUIRE(tickbook::Side::Buy != tickbook::Side::Sell);
}
