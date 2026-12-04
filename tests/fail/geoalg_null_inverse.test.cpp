// EXPECT: has no inverse
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A null vector (it squares to 0) has no inverse: dividing by it is an error.
#include <q/units.hpp>

namespace q::units {
inline constexpr auto eps = q::basis_vector<"eps", q::geometric<0>>;
} // namespace q::units

int main() {
    using namespace q;
    auto q = 1_q / (1_q * eps);
    (void)q;
}
