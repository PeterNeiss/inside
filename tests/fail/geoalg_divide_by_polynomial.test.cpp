// EXPECT: the divisor is a polynomial
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A polynomial has no inverse: divmod divides with a remainder.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>
using namespace q::literals;

namespace q::units {
inline constexpr auto x = q::basis_vector<"x", q::polynomial>;
} // namespace q::units
using namespace q::units;

int main() {
    auto r = 1_q / (1_q + 1_q * x);
    (void)r;
}
