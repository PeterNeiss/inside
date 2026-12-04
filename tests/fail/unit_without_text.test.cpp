// EXPECT: names no unit in ins::units
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A unit's type is its text, read where its value is needed: a unit whose tag no text finds (declared outside
// ins::units) cannot take part in arithmetic.
#include <inside/units.hpp>

namespace mine {
inline constexpr auto px = ins::base_unit<"px", "screen">;
} // namespace mine

int main() {
    constexpr auto area = mine::px * mine::px;
    (void)area;
}
