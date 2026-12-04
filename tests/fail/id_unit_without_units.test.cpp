// EXPECT: a quantity's type needs
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Without <q/units.hpp> a unit has no meaning.
#include <q/id.hpp>

int main() {
    q::id<"[0..9] [m]"> x;
    (void)x;
}
