// EXPECT: float limit
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// 0.1 is 3602879701896397/2^55 in binary, so deriving the notch from it would
// give a 2^-55 grid; grid{lo, hi} rejects it and points to 0.1_q.
#include <q/id.hpp>

using namespace q;

int main() {
    id<key{grid{0.1, 1}}> x{1};
    (void)x;
}
