// EXPECT: inner and geometric basis vectors do not multiply
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// An inner basis vector and a geometric one have no product.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>
using namespace q::literals;

namespace q::units {
inline constexpr auto b1 = q::basis_vector<"b1", q::inner>;
inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<+1>>;
} // namespace q::units
using namespace q::units;

int main() {
    auto p = (1_q * b1) * (1_q * e1);
    (void)p;
}
