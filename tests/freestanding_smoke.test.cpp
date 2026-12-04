// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Freestanding-leaning smoke test: every public header but the text ones (inside/io.hpp, units/io.hpp), with
// exceptions off (-fno-exceptions, set by CMake). Proves the library needs neither <string> nor the exception
// ABI on its own surface - a custom ins::error_handler stands in for the default throw. Runs as the ctest test of
// the same name.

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
#ifndef INSIDE_MATH_NO_FP // <random> pulls <cmath>
    #include <inside/inside/random.hpp>
    #include <inside/units/random.hpp>
#endif

#include <cstdio>

namespace {
volatile ins::error g_last{};

[[noreturn]] void trap_handler(ins::error code, const char* /*what*/) {
    g_last = code;
    for (;;) {
    } // a bare-metal target would reset/halt
}
} // namespace

int main() {
    ins::set_error_handler(&trap_handler);

    // clamp / wrap resolve without invoking the handler
    ins::id<"[0..100] clamp"> a{200}; // -> 100
    ins::id<"[0..9] wrap">    w{13};  // -> 3

    // error-code channel reports without throwing
    ins::error          ec{};
    ins::id<"[0..100]"> x{0};
    x.on_error(ec) = 150;

    // a checked arithmetic op that stays in range: its result's own grid
    const ins::id<"[0..100]"> s0{40};
    const auto                s = s0 + ins::id<"[0..10]">{10}; // 50, on [0, 110]

    std::printf("a=%d w=%d s=%d ec=%d\n",
                static_cast<int>(ins::detail::to_value(a)),
                static_cast<int>(ins::detail::to_value(w)),
                static_cast<int>(ins::detail::to_value(s)),
                static_cast<int>(ec));

    return (ec != ins::error{}) ? 0 : 1; // ec must have been set (overflow)
}
