#pragma once

#include <tickbook/types.hpp>

namespace tickbook {

/// One trader's instruction to buy or sell. Plain data: it does not check itself,
/// the book rejects invalid orders (such as quantity 0) when they arrive.
struct Order {
    OrderId id{0};
    Side side{Side::Buy};
    Price price{0};
    Quantity quantity{0};
};

} // namespace tickbook
