// EXPECT: has no inverse
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A null vector (it squares to 0) has no inverse: dividing by it is an error.
#include <inside/units.hpp>

namespace ins::units {
inline constexpr auto eps = ins::basis_vector<"eps", ins::geometric<0>>;
} // namespace ins::units

int main() {
    using namespace ins;
    auto q = 1_q / (1_q * eps);
    (void)q;
}
