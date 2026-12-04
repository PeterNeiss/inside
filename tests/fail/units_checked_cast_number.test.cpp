// EXPECT: write exact_cast<Q>
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// exact_cast into a quantity takes a quantity.
#include <q/units.hpp>

int main() {
    using namespace q;
    (void)exact_cast<id<"[0..100] [m]">>(42);
}
