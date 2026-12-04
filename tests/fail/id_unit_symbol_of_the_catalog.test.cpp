// EXPECT: needs a symbol of its own
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// A unit of your own whose symbol the catalog reads (km, one of its prefixed units) is an error where it is
// declared: its type is its text, and the text km names the catalog's kilometre.
#include <q/units.hpp>
inline constexpr auto own_km = q::base_unit<"km", "own_length">;
int main() {
    q::id<q::quantity_key<own_km, q::id<q::key{q::grid{0, 9}}>>> x;
    (void)x;
}
