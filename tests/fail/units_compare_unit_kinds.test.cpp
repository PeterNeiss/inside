// EXPECT: comparing units of different kinds
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Two units compare as one of each: Hz and Bq are both 1/s, but separate kinds, so they do not compare.
#include <inside/units.hpp>

int main() {
    using namespace ins;
    return si::hertz == si::becquerel;
}
