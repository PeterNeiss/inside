// EXPECT: basis vectors are geometric ones
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The exponential of a polynomial variable is no polynomial.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>
#include <q/units/math.hpp>
using namespace q::literals;

namespace q::units {
inline constexpr auto x = q::basis_vector<"x", q::polynomial>;
} // namespace q::units
using namespace q::units;

int main() {
    using angle = q::id<"[-1..1] 1/1024">;
    auto e      = q::math::exp<q::per<1024>>(1_q + angle{0.5} * x);
    (void)e;
}
