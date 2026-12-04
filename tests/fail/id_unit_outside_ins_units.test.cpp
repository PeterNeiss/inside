// EXPECT: expected a unit in ins::units
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A text reads units in ins::units only (and the namespaces in it): one declared elsewhere names nothing.
#include <inside/units.hpp>

namespace mine {
inline constexpr auto px = ins::base_unit<"px", "screen">;
} // namespace mine

int main() {
    ins::id<"[0..9] [px]"> x;
    (void)x;
}
