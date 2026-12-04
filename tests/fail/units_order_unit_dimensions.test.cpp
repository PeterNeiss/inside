// EXPECT: comparing units of different dimensions
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Units have an order within one dimension (si::metre < km), none across dimensions.
#include <q/units.hpp>

int main() {
    using namespace q;
    return si::metre < si::second;
}
