// EXPECT: a unit is defined by a constant
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A unit_def is defined by a constant quantity, not by a range of them.
#include <q/units.hpp>

inline constexpr q::unit_def span_def{"span", q::id<"[0..2] [m]">{1, q::si::metre}};

int main() {}
