// EXPECT: this unit carries a sign
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// e2 e1 is -(e1 e2): a quantity's unit has no sign, the number does.
#include <q/units.hpp>

namespace q::units {
inline constexpr auto e1_basis_vector = q::basis_vector<"e1", q::geometric<1>>;
inline constexpr auto e2_basis_vector = q::basis_vector<"e2", q::geometric<1>>;
} // namespace q::units

int main() {
    using namespace q;
    id<quantity_key<e2_basis_vector * e1_basis_vector, id<key{grid{0, 10}}>>> q{};
    (void)q;
}
