// EXPECT: is a unit of another quantity
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A number in seconds is no length.
#include <q/units.hpp>

int main() {
    using namespace q;
    id<"[0..100] [m]"> d{42, si::second};
    (void)d;
}
