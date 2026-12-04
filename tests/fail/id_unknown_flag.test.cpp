// EXPECT: expected a flag: clamp, wrap
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A flag is one of the policy words.
#include <q/id.hpp>

int main() {
    q::id<"[0..9] clampy"> x;
    (void)x;
}
