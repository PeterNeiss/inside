// EXPECT: multiplies by a power of pi
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// degree → radian has no exact grid: .in() refuses it, value_cast rounds.
#include <q/units.hpp>

int main() {
    using namespace q;
    auto r = (90_q * si::degree).in(si::radian);
    (void)r;
}
