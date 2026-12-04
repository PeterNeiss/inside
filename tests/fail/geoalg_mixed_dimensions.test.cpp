// EXPECT: adding multivectors of different dimensions
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A multivector's parts have one dimension but for their blades: a vector in
// metres does not take a part in seconds.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>

namespace q::units {
inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<1>>;
inline constexpr auto e2 = q::basis_vector<"e2", q::geometric<1>>;
inline constexpr auto e3 = q::basis_vector<"e3", q::geometric<1>>;
} // namespace q::units

int main() {
    using namespace q;
    auto v = 1_q * si::metre * e1 + 1_q * si::metre * e2;
    auto w = v + 1_q * si::second * e3;
    (void)w;
}
