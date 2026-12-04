// EXPECT: add to a multivector - include
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Quantities of different blades add to a multivector, which needs
// units/geoalg.hpp; the message names it.
#include <q/units.hpp>

namespace q::units {
inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<1>>;
} // namespace q::units

int main() {
    using namespace q;
    auto z = 3_q + 4_q * e1;
    (void)z;
}
