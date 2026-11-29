// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// The units machinery without the catalog:
// dimensions, magnitudes, kinds, units, references, quantities and points,
// and the tools for units of your own (unit, base_unit, kind, origin, base_dimension).
// <inside/units.hpp> adds the catalog (units/systems.hpp).
#ifndef INSIDE_UNITS_CORE_HPP
#define INSIDE_UNITS_CORE_HPP

#include <inside/inside/detail/config.hpp>

#include <inside/units/detail/algebra.hpp>
#include <inside/units/detail/quantity.hpp>
#include <inside/units/detail/point.hpp>
#include <inside/units/detail/define.hpp>

#undef INSIDE_UNITS_WHY_PI
#undef INSIDE_UNITS_WHY_GEOALG
#undef INSIDE_UNITS_WHY_SIGN

#endif // INSIDE_UNITS_CORE_HPP
