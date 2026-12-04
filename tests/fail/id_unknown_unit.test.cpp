// EXPECT: expected a unit in q::units
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A unit in an id's text is one visible where the type is named.
#include <q/units.hpp>

int main() {
    q::id<"[0..9] [furlong]"> x;
    (void)x;
}
