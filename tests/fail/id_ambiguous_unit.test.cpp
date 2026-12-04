// EXPECT: expected a symbol one unit in q::units has
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Two visible units with one symbol (and different content) leave the symbol unread.
#include <q/units.hpp>
namespace q::units {
inline constexpr auto xa = q::base_unit<"xu", "dim_a">;
inline constexpr auto xb = q::base_unit<"xu", "dim_b">;
} // namespace q::units
int main() {
    q::id<"[0..9] [xu]"> x;
    (void)x;
}
