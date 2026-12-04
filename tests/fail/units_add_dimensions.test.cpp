// EXPECT: of different dimensions
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A length and a duration do not add.
#include <q/units.hpp>

int main() {
    using namespace q;
    auto s = 1_q * si::metre + 1_q * si::second;
    (void)s;
}
