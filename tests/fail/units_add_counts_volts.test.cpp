// EXPECT: of different dimensions
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// ADC counts as a base dimension of their own: a reading never adds to a
// voltage.
#include <q/units.hpp>

namespace q::units {
inline constexpr auto count_dim       = q::base_dimension<"count">;
inline constexpr auto adc_counts_kind = q::kind<"adc_counts", count_dim>;
inline constexpr auto cts_unit        = q::unit<"cts", adc_counts_kind>;
} // namespace q::units

int main() {
    using namespace q;
    auto s = 1_q * cts_unit + 1_q * si::volt;
    (void)s;
}
