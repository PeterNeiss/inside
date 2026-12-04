// EXPECT: a raw number has no grid
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A raw scalar has no grid: 42 * m names 42_q instead.
#include <q/units.hpp>

int main() {
    using namespace q;
    auto q = 42 * si::metre;
    (void)q;
}
