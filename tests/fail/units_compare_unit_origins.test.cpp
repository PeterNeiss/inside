// EXPECT: comparing units of different origins
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// ℃ and K have one step, but their points count from different zeros: the units do not compare.
#include <inside/units.hpp>

int main() {
    using namespace ins;
    return si::degree_Celsius == si::kelvin;
}
