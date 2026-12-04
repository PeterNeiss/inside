// EXPECT: expected a unit in q::units
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A text reads units in q::units only (and the namespaces in it): one declared elsewhere names nothing.
#include <q/units.hpp>

namespace mine {
inline constexpr auto px = q::base_unit<"px", "screen">;
} // namespace mine

int main() {
    q::id<"[0..9] [px]"> x;
    (void)x;
}
