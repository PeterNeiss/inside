// EXPECT: is a logarithm
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The antiderivative of 1/x is log x, no polynomial.
#include <q/units.hpp>
#include <q/units/polynomial.hpp>
using namespace q::literals;

namespace q::units {
inline constexpr auto x = q::basis_vector<"x", q::polynomial>;
} // namespace q::units
using namespace q::units;

int main() {
    auto f = q::antiderivative(1_q / (1_q * x), x);
    (void)f;
}
