// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Control case: valid code that MUST compile through the same harness — a
// broken harness (misconfigured compiler, always-failing builds) fails here.
#include <q/id.hpp>

using namespace q;

int main() {
    q::id<"[0..100]"> percent{50};
    auto                  sum = percent + 1_q;
    (void)sum;
}
