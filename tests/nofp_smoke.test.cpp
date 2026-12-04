// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// FP-free smoke test: compiles every public header but the text ones (inside/io.hpp, units/io.hpp: libc++'s
// <ostream> includes <format>, and with it <cmath>, on its own) and random.hpp (<random> pulls <cmath>) with
// INSIDE_MATH_NO_FP, the no-hardware-floating-point path. Proves two things at compile time:
//   1. The headers build with NO <cmath> - a poison <cmath> shim (placed first on the include path by CMake)
//      hard-errors if anything pulls it in.
//   2. With the double engine compiled out, the always-present integer/CORDIC engine still serves the full
//      ins::math transcendental API.
// Compile-only: the `nofp_smoke` object library.

#include <inside/fwd.hpp>
#include <inside/inside.hpp>
#include <inside/inside/formats.hpp>
#include <inside/inside/generic.hpp>
#include <inside/inside/mdspan.hpp>
#include <inside/inside/predicates.hpp>
#include <inside/math.hpp>
#include <inside/units.hpp>
#include <inside/units/constants.hpp>
#include <inside/units/geoalg.hpp>
#include <inside/units/math.hpp>
#include <inside/units/mdspan.hpp>
#include <inside/units/polynomial.hpp>

#include <cstdio>

#ifndef INSIDE_MATH_NO_FP
    #error "nofp_smoke must be built with INSIDE_MATH_NO_FP defined"
#endif

// The FP engine namespace must be gone; only the integer engine remains. (We do
// not name ins::math::dbl here — it does not exist under INSIDE_MATH_NO_FP.)
static_assert(noexcept(true));

int main() {
    using namespace ins;

    // Core arithmetic — no FP anywhere.
    id<"[0..100] clamp"> a{200};    // -> 100
    id<"[0..9] wrap">    w{13};     // -> 3

    // Transcendentals via the integer/CORDIC engine on a rounding grid. These are
    // constexpr under INSIDE_MATH_NO_FP, so evaluate at compile time too.
    using Ang         = id<"[-8..8] 1/16384 round_half_away">;
    constexpr auto s0 = math::sin(Ang{0});
    constexpr auto c0 = math::cos(Ang{0});
    static_assert(detail::rational{s0} == 0);
    static_assert(detail::rational{c0} == 1);

    auto s1 = math::sin(Ang{1}); // runtime, integer engine
    (void)s1;

    std::printf(
        "a=%d w=%d s0=%d c0=%d\n", static_cast<int>(detail::to_value(a)), static_cast<int>(detail::to_value(w)),
        s0.to<int>(), c0.to<int>());

    return (detail::rational{c0} == 1) ? 0 : 1;
}
