// EXPECT: a kind's name is letters, digits and _
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A kind's name is spelled by a quantity's type, so it is an identifier.
#include <q/units.hpp>
inline constexpr auto depth = q::kind<"water depth", q::isq::length>;
int main() {
    auto x = depth;
    (void)x;
}
