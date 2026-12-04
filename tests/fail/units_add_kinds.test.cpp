// EXPECT: of different kinds
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Hz and Bq are both 1/s, but separate kinds: they do not add.
#include <q/units.hpp>

int main() {
    using namespace q;
    auto s = 1_q * si::hertz + 1_q * si::becquerel;
    (void)s;
}
