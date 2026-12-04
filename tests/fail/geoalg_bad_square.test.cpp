// EXPECT: a basis vector squares to
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A basis vector squares to +1, -1 or 0, nothing else.
#include <q/units.hpp>

inline constexpr auto e1 = q::basis_vector<"e1", q::geometric<2>>;

int main() {}
