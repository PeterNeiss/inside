// EXPECT: expected an origin in q::units
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A point's origin is one visible where the type is named.
#include <q/units.hpp>

int main() {
    q::id<"[0..9] [K] @nowhere"> x;
    (void)x;
}
