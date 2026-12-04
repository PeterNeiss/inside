// EXPECT: the argument's parts are numbers times blades
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A bivector in metres: e^x needs a dimensionless argument.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>
#include <q/units/math.hpp>

namespace q::units {
inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<1>>;
inline constexpr auto e2 = q::basis_vector<"e2", q::geometric<1>>;
} // namespace q::units

int main() {
    using namespace q;
    using I   = id<"[-1..1] 1/64 round_half_away">;
    using dom = id<"[-1..1] 1/64 [m*e1*e2] round_half_away">;
    using cod = multivector<I, id<"[-1..1] 1/64 [e1*e2] round_half_away">>;
    (void)math::exp<cod>(dom{I{1}, si::metre * e1 * e2});
}
