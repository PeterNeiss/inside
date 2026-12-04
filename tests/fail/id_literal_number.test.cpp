// EXPECT: _q: expected a number at 0
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A value literal starts with its number.
#include <q/id.hpp>

int main() {
    using namespace q;
    auto x{"x [0..9]"_q};
    (void)x;
}
