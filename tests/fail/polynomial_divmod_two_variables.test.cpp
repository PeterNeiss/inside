// EXPECT: polynomials in one variable
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Division with a remainder is unique only in one variable.
#include <q/units.hpp>
#include <q/units/polynomial.hpp>
using namespace q::literals;

namespace q::units {
inline constexpr auto x = q::basis_vector<"x", q::polynomial>;
inline constexpr auto y = q::basis_vector<"y", q::polynomial>;
} // namespace q::units
using namespace q::units;

int main() {
    auto r = q::divmod(1_q * x * y + 1_q, 1_q * x + 1_q);
    (void)r;
}
