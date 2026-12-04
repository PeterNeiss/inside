// EXPECT: expected a kind in q::units
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A kind in an id's text is one visible where the type is named.
#include <q/units.hpp>

int main() {
    q::id<"[0..9] [m]{depthh}"> x;
    (void)x;
}
