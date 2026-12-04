// EXPECT: a reference.s text names no unit and kind in ins::units
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A reference tag's type is its text ([m]{depth}): a kind that no text finds (declared outside ins::units) makes
// no reference tag.
#include <inside/units.hpp>

namespace mine {
inline constexpr auto depth = ins::kind<"depth", ins::isq::length>;
} // namespace mine

int main() {
    constexpr auto r = mine::depth[ins::si::metre];
    (void)r;
}
