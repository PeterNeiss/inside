// EXPECT: or 42_q
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A number alone names no unit: Q{42, si::metre} or 42_q * si::metre.
#include <q/units.hpp>

int main() {
    using namespace q;
    id<"[0..100] [m]"> d{42};
    (void)d;
}
