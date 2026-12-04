// EXPECT: a constant is irrational
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A constant has no exact value on a grid: storing it needs a rounding mode.
#include <q/math/constants.hpp>

int main() {
    using namespace q;
    id<"[0..4] 1/1024"> x = math::pi;
    (void)x;
}
