// EXPECT: of different dimensions
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A base dimension of your own is a dimension like the SI ones: money does
// not add to a length.
#include <q/units.hpp>

namespace q::units {
inline constexpr auto currency_dim = q::base_dimension<"currency">;
inline constexpr auto money_kind   = q::kind<"money", currency_dim>;
inline constexpr auto euro         = q::unit<"EUR", money_kind>;
} // namespace q::units

int main() {
    using namespace q;
    auto s = 1_q * euro + 1_q * si::metre;
    (void)s;
}
