// EXPECT: the step must divide the range of T evenly
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// cursor<T, Step> checks its step against T at compile time.
#include <q/id.hpp>

int main() {
    using namespace q;
    using bad = cursor<id<"[0..10]">, 3>;
    bad b;
    (void)b;
}
