// EXPECT: math::log: no closed form
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// e₁e₂ + e₃e₄ in G(4,0): the two bivectors commute, so the argument's square
// is no scalar and log has no closed form.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>
#include <q/units/math.hpp>

namespace q::units {
inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<1>>;
inline constexpr auto e2 = q::basis_vector<"e2", q::geometric<1>>;
inline constexpr auto e3 = q::basis_vector<"e3", q::geometric<1>>;
inline constexpr auto e4 = q::basis_vector<"e4", q::geometric<1>>;
} // namespace q::units

int main() {
    using namespace q;
    using I   = id<"[-1..1] 1/64 round_half_away">;
    using dom = multivector<id<"[-1..1] 1/64 [e1*e2] round_half_away">, id<"[-1..1] 1/64 [e3*e4] round_half_away">>;
    using cod = multivector<I, id<"[-1..1] 1/64 [e1*e2] round_half_away">, id<"[-1..1] 1/64 [e3*e4] round_half_away">, id<"[-1..1] 1/64 [e1*e2*e3*e4] round_half_away">>;
    const dom x{I{1} * (e1 * e2) + I{1} * (e3 * e4)};
    (void)math::log<cod>(x);
}
