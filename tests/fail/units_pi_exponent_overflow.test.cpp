// EXPECT: a pi exponent past 127
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Two magnitudes with a factor of pi, each to the 127th power: the power of pi (254) does not fit a magnitude.
// (A unit's type cannot hold such a power: a unit's text holds exponents up to 9.)
#include <q/units.hpp>

int main() {
    using namespace q;
    constexpr auto m = magnitude_of(si::degree.value).pow(127) * magnitude_of(si::arcminute.value).pow(127);
    (void)m;
}
