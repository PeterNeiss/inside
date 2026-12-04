// EXPECT: CoDomain must hold the scalar part and every blade of the argument
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// exp of a complex number onto its bivector part alone: the scalar part e^a·cos b
// has nowhere to go.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>
#include <q/units/math.hpp>

namespace q::units {
inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<1>>;
inline constexpr auto e2 = q::basis_vector<"e2", q::geometric<1>>;
} // namespace q::units

int main() {
    using namespace q;
    using I   = id<"[-4..4] 1/64 round_half_away">;
    using dom = multivector<I, id<"[-4..4] 1/64 [e1*e2] round_half_away">>;
    using cod = id<"[-4..4] 1/64 [e1*e2] round_half_away">;
    (void)math::exp<cod>(dom{I{1} + I{1} * (e1 * e2)});
}
