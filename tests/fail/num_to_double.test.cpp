// EXPECT: read a floating point with x.to<double>()
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// An inside has no operator double: a double is read with to<double>(), which names its rounding.
#include <q/id.hpp>

int main() {
    using namespace q;
    const id<"[0..1] 1/1024"> x{0.25_q};
    const double d = static_cast<double>(x);
    (void)d;
}
