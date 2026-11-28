// EXPECT: Lower must not pass Upper
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// An interval runs from Lower up to Upper.
#include <inside/inside.hpp>

int main() {
    using namespace ins;
    id<key{grid{interval{10, 0}, 1}}> x{5};
    (void)x;
}
