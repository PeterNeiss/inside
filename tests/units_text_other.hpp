// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The second translation unit of units_text.test.cpp: it parses the same quantity type without seeing the cent,
// so its parse<dollars> is a specialization of its own.
#ifndef LIBQ_TESTS_UNITS_TEXT_OTHER_HPP
#define LIBQ_TESTS_UNITS_TEXT_OTHER_HPP

#include <q/units.hpp>

#include <expected>
#include <string_view>

namespace q::units::units_text_other {
inline constexpr auto USD  = q::base_unit<"USD", "dollar">;
inline constexpr auto item = q::base_unit<"item", "count">;
using dollars              = q::id<"[0..1000] 1/100 [USD]">;

std::expected<dollars, q::error> parse_dollars(std::string_view text);
} // namespace q::units::units_text_other

#endif // LIBQ_TESTS_UNITS_TEXT_OTHER_HPP
