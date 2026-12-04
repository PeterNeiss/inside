// EXPECT: no grid point lies between the limits
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// An open grid needs a point strictly between its limits.
#include <q/id.hpp>

int main() {
    using namespace q;
    id<key{grid{0, 1, bounds::open}}> x{0};
    (void)x;
}
