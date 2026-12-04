// EXPECT: a raw number has no grid
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A dimensionless quantity adds a number with a grid: 5 % + 1_q is 105 %, 5 % + 1 names 1_q instead.
#include <inside/units.hpp>

int main() {
    using namespace ins;
    auto q = 5_q * units::percent + 1;
    (void)q;
}
