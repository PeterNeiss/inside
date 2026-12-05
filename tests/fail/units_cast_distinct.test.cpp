// EXPECT: across a distinct kind's boundary
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// kind_cast cannot cross a distinct kind's boundary (rad → a dimensionless 1).
#include <q/units.hpp>

int main() {
    using namespace q;
    auto q = kind_cast<isq::dimensionless>(1_q * si::radian);
    (void)q;
}
