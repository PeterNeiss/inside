// EXPECT: only a continuous grid carries a max_denominator
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A point has one value: no denominator bound.
#include <q/id.hpp>

int main() {
    using namespace q;
    id<key{grid{interval{1, 1}, max_denominator{10}}}> x{1};
    (void)x;
}
