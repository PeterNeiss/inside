// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Freestanding-leaning smoke test: every public header but the text ones (id/io.hpp, units/io.hpp), with
// exceptions off (-fno-exceptions, set by CMake). Proves the library needs neither <string> nor the exception
// ABI on its own surface - an error handler of its own (set_error_handler) stands in for the default, which prints
// and aborts. Runs as the ctest test of
// the same name.

#include <q/fwd.hpp>
#include <q/id.hpp>
#include <q/id/formats.hpp>
#include <q/id/generic.hpp>
#include <q/id/mdspan.hpp>
#include <q/id/predicates.hpp>
#include <q/math.hpp>
#include <q/units.hpp>
#include <q/units/constants.hpp>
#include <q/units/geoalg.hpp>
#include <q/units/math.hpp>
#include <q/units/mdspan.hpp>
#include <q/units/polynomial.hpp>
#ifndef LIBQ_MATH_NO_FP // <random> pulls <cmath>
    #include <q/id/random.hpp>
    #include <q/units/random.hpp>
#endif

#include <cstdio>

namespace {
volatile q::error g_last{};

[[noreturn]] void trap_handler(q::error code, const char* /*what*/) {
    g_last = code;
    for (;;) {
    } // a bare-metal target would reset/halt
}
} // namespace

int main() {
    q::set_error_handler(&trap_handler);

    // clamp / wrap resolve without invoking the handler
    q::id<"[0..100] clamp"> a{200}; // -> 100
    q::id<"[0..9] wrap">    w{13};  // -> 3

    // error-code channel reports without throwing
    q::error          ec{};
    q::id<"[0..100]"> x{0};
    x.on_error(ec) = 150;

    // a checked arithmetic op that stays in range: its result's own grid
    const q::id<"[0..100]"> s0{40};
    const auto                s = s0 + q::id<"[0..10]">{10}; // 50, on [0, 110]

    std::printf("a=%d w=%d s=%d ec=%d\n",
                static_cast<int>(q::detail::to_value(a)),
                static_cast<int>(q::detail::to_value(w)),
                static_cast<int>(q::detail::to_value(s)),
                static_cast<int>(ec));

    return (ec != q::error{}) ? 0 : 1; // ec must have been set (overflow)
}
