// EXPECT: points of different absolute origins
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Two points counted from unrelated absolute origins have no difference.
#include <inside/units.hpp>

namespace ins::units {
inline constexpr auto other_zero = ins::origin<"other_zero", ins::base_dimension<"thermodynamic_temperature">>;
} // namespace ins::units

int main() {
    using namespace ins;
    const auto a = other_zero + 5_q * si::kelvin;
    const auto b = point<si::kelvin>(1_q);
    auto       d = a.quantity_from(si::absolute_zero);
    (void)b;
    (void)d;
}
