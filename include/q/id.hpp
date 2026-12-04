// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Public umbrella header: include this to get the full `q::inside` API.
// The core type (id/detail/core.hpp) and its comparisons (id/compare.hpp),
// plus the free-function layers that depend on the complete type:
// casts, arithmetic operators, inside_range and cursor, and the std::numeric_limits and std::hash specializations.
// Those follow id/detail/core.hpp because they need `id<key{G, P}>` fully defined.
#ifndef LIBQ_ID_HPP
#define LIBQ_ID_HPP

#include <q/id/detail/config.hpp>

#include <q/id/detail/core.hpp>
#include <q/id/compare.hpp>
#include <q/id/casts.hpp>
#include <q/id/arithmetic.hpp>
#include <q/id/range.hpp>
#include <q/id/cursor.hpp>
#include <q/id/numeric_limits.hpp>

#undef LIBQ_WHY_rational

#endif // LIBQ_ID_HPP
