// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// <inside/fwd.hpp> alone names the library's types, and defines none of them: compile-only.

#include <inside/fwd.hpp>

#if defined(INSIDE_INSIDE_DETAIL_CORE_HPP) || defined(INSIDE_UNITS_DETAIL_ALGEBRA_HPP)
    #error "<inside/fwd.hpp> pulled in a definition header"
#endif

#include <concepts>

void store(const ins::id<"[0..100] 1/4 clamp">& x);
void track(ins::id<"[0..300] [km/h]">* speed);
template <ins::unit_key U>
void unit_of(ins::unit_t<U>);
template <ins::reference_key R>
void reference_of(ins::reference_t<R>);

// The keys are complete; every spelling of a grid and policy is one type.
static_assert(std::same_as<ins::id<"[0..10] clamp">, ins::id<"[0..10]  clamp">>);
static_assert(sizeof(ins::unit_key) == 256 && sizeof(ins::reference_key) == 512);
