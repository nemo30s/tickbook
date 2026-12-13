#include <catch2/catch_test_macros.hpp>
#include <tickbook/order.hpp>
#include <tickbook/types.hpp>

TEST_CASE("an order reads back the values it was created with") {
    const tickbook::Order order{
        .id = 1, .side = tickbook::Side::Sell, .price = 120, .quantity = 500};

    REQUIRE(order.id == 1);
    REQUIRE(order.side == tickbook::Side::Sell);
    REQUIRE(order.price == 120);
    REQUIRE(order.quantity == 500);
}
