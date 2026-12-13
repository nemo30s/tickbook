#pragma once

#include <cstdint>

namespace tickbook {

/// price in ticks
using Price = std::int64_t;
/// units of the instrument
using Quantity = std::int64_t;
/// unique among orders in the book
using OrderId = std::uint64_t;
/// the side of the order, buy or sell, which decides whether it rests with the bids or the asks
enum class Side : std::uint8_t { Buy, Sell };

} // namespace tickbook
