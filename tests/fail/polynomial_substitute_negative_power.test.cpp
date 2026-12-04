// EXPECT: negative power of the variable
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// substitute takes x to the powers 0 and up: 1/x at 0 has no value.
#include <q/units.hpp>
#include <q/units/polynomial.hpp>
using namespace q::literals;

namespace q::units {
inline constexpr auto x = q::basis_vector<"x", q::polynomial>;
} // namespace q::units
using namespace q::units;

int main() {
    auto v = q::substitute(1_q + 1_q / (1_q * x), x, 2_q);
    (void)v;
}
