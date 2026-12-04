// EXPECT: this unit carries a sign
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// e2 e1 is -(e1 e2): a quantity's unit has no sign, the number does.
#include <inside/units.hpp>

namespace ins::units {
inline constexpr auto e1_basis_vector = ins::basis_vector<"e1", ins::geometric<1>>;
inline constexpr auto e2_basis_vector = ins::basis_vector<"e2", ins::geometric<1>>;
} // namespace ins::units

int main() {
    using namespace ins;
    id<quantity_key<e2_basis_vector * e1_basis_vector, id<key{grid{0, 10}}>>> q{};
    (void)q;
}
