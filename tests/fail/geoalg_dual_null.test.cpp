// EXPECT: use complement
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The dual divides by the pseudoscalar, which a null vector makes 0: the
// projective algebra takes the complement instead.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>

namespace q::units {
inline constexpr auto p0 = q::basis_vector<"p0", q::geometric<0>>;
inline constexpr auto p1 = q::basis_vector<"p1", q::geometric<1>>;
} // namespace q::units

int main() {
    using namespace q;
    auto d = dual(1_q * p1, p0 * p1);
    (void)d;
}
