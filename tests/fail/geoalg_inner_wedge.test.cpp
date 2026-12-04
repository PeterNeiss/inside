// EXPECT: take geometric basis vectors
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Inner basis vectors have only their dot product: no wedge, no contractions.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>
using namespace q::literals;

namespace q::units {
inline constexpr auto b1 = q::basis_vector<"b1", q::inner>;
inline constexpr auto b2 = q::basis_vector<"b2", q::inner>;
} // namespace q::units
using namespace q::units;

int main() {
    auto w = q::wedge(1_q * b1, 1_q * b2);
    (void)w;
}
