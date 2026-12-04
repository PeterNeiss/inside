// EXPECT: a blade's part is a quantity
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A multivector's blade part is a quantity: {3, 4_q * i}, not {3, 4}.
#include <q/units/geoalg.hpp>

namespace q::units {
inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<1>>;
inline constexpr auto e2 = q::basis_vector<"e2", q::geometric<1>>;
} // namespace q::units

int main() {
    using namespace q;
    constexpr auto i = e1 * e2;
    using I          = id<"[-10..10]">;
    const multivector<I, id<quantity_key<i, I>>> z{3, 4};
    (void)z;
}
