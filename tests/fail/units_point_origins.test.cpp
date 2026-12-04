// EXPECT: points of different absolute origins
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Two points counted from unrelated absolute origins have no difference.
#include <q/units.hpp>

namespace q::units {
inline constexpr auto other_zero = q::origin<"other_zero", q::base_dimension<"thermodynamic_temperature">>;
} // namespace q::units

int main() {
    using namespace q;
    const auto a = other_zero + 5_q * si::kelvin;
    const auto b = point<si::kelvin>(1_q);
    auto       d = a.quantity_from(si::absolute_zero);
    (void)b;
    (void)d;
}
