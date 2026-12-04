// EXPECT: basis vectors are geometric ones
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// log and sqrt take geometric basis vectors: an inner vector has only its dot product.
#include <q/units.hpp>
#include <q/units/geoalg.hpp>
#include <q/units/math.hpp>

namespace q::units {
inline constexpr auto b1 = q::basis_vector<"b1", q::inner>;
} // namespace q::units

int main() {
    using namespace q;
    using I   = id<"[1..4] 1/64 round_half_away">;
    using dom = multivector<I, id<"[1..4] 1/64 [b1] round_half_away">>;
    (void)math::sqrt(dom{I{2} + I{1} * b1});
}
