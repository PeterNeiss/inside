// EXPECT: a leading 0 makes an octal literal
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// C++ reads 010 as eight; the literal grammar is decimal, so it would
// silently be ten: refused.
#include <q/id.hpp>

int main() {
    using namespace q;
    auto x = 010_q;
    (void)x;
}
