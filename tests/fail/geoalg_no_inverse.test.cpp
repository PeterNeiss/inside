// EXPECT: no inverse of the form
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// An even element of G(4,0) with two commuting bivectors: x times its reverse
// has a grade-4 part, so inverse() does not apply.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>

namespace q::units {
inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<1>>;
inline constexpr auto e2 = q::basis_vector<"e2", q::geometric<1>>;
inline constexpr auto e3 = q::basis_vector<"e3", q::geometric<1>>;
inline constexpr auto e4 = q::basis_vector<"e4", q::geometric<1>>;
} // namespace q::units

int main() {
    using namespace q;
    auto x = 1_q + 1_q * e1 * e2 + 1_q * e3 * e4;
    auto y = inverse(x);
    (void)y;
}
