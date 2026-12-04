// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Forward declarations, as <iosfwd> is for the streams: a header that only names the library's types includes this
// instead of the definitions (inside.hpp, units.hpp, math.hpp).
//
//   void store(const ins::id<"[0..100] 1/4 clamp">& x);   // an inside
//   ins::id<"[0..300] [km/h]">* speed;                     // a quantity: its unit's text is kept, read later
//   template <ins::unit_key U> void f(ins::unit_t<U>);     // a unit tag
//
// It holds id, key, grid, grid_number, interval, the policy flags and ins::error (inside/key.hpp), and unit_key,
// reference_key, unit_t, reference_t, kind_t and origin_t (units/detail/keys.hpp). A key is a template argument
// of class type, so it is complete here; the types it names are not. A unit's own text (unit_t<"km/h">) is read
// by the units headers.
#ifndef INSIDE_FWD_HPP
#define INSIDE_FWD_HPP

#include <inside/inside/detail/config.hpp>

#include <inside/inside/key.hpp>
#include <inside/units/detail/keys.hpp>

#endif // INSIDE_FWD_HPP
