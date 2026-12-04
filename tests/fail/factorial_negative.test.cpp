// EXPECT: the counts are insides on the integers from 0
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// factorial counts: its input grid starts at 0 or above.
#include <q/id.hpp>
#include <q/math.hpp>

int main() {
    using namespace q;
    (void)math::factorial(id<"[-1..5]">{});
}
