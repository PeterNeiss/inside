// EXPECT: clamp and wrap are mutually exclusive
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Contradictory out-of-range policies on one inside are rejected in the class
// body's mutual-exclusion static_asserts.
#include <q/id.hpp>

int main() {
    q::id<q::key{q::grid{0, 100}, q::clamp | q::wrap}> contradictory{};
    (void)contradictory;
}
