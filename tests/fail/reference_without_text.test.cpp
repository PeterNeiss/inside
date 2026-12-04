// EXPECT: a reference.s text names no unit and kind in q::units
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A reference tag's type is its text ([m]{depth}): a kind that no text finds (declared outside q::units) makes
// no reference tag.
#include <q/units.hpp>

namespace mine {
inline constexpr auto depth = q::kind<"depth", q::isq::length>;
} // namespace mine

int main() {
    constexpr auto r = mine::depth[q::si::metre];
    (void)r;
}
