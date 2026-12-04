// EXPECT: is not on the grid's notch
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A checked store that fails in a constant expression names the code and the fix.
#include <q/id.hpp>

using namespace q;

constexpr id<"[0..100] 1/100"> price{3.49}; // 3.49 is no multiple of 1/100

int main() {}
