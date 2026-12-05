// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
// Codegen guard for the arithmetic fast paths.
//
// num's headline claim is zero-overhead, autovec-friendly arithmetic: when
// every operand is integer-aligned on the same kind of grid, `a + b` must lower
// to a plain machine add — no branch into the checked/clamp/rational fallback,
// and a loop over it must still vectorize. A refactor (or a stray runtime check)
// can silently break either property while every functional test still passes.
//
// This TU is never run. It is compiled at -O2 and inspected with objdump by
// tests/check_codegen.sh, which asserts that every function is call-free — i.e.
// the integer fast path stayed fully inlined to a bare machine add, with no
// fallback to the error handler / rational path leaking in. Whether add_loop
// autovectorizes is reported but not gated (it varies by compiler version).
//
// The functions are extern "C" so the symbol names survive un-mangled and the
// disassembly is easy to slice. x86-64 GCC only (see CMakeLists guard).

#include <q/id.hpp>
#include <q/id/formats.hpp>
#include <q/units.hpp>
#include <cstddef>

using namespace q;

// A plain integer grid: native integer storage, integer-aligned. `x + y` widens
// the grid type but stays on the integer fast path.
using I = id<"[-1000000..1000000]">;

// Scalar fast path: must be a bare integer add, no call into any fallback.
extern "C" long num_perf_add_fast(long a, long b) {
    I x = I::from_raw(static_cast<I::raw_type>(a), unsafe);
    I y = I::from_raw(static_cast<I::raw_type>(b), unsafe);
    return static_cast<long>((x + y).raw());
}

// Vectorizable fast path: the same add over arrays must emit packed SIMD.
extern "C" void
num_perf_add_loop(const long* __restrict a, const long* __restrict b, long* __restrict out, std::size_t n) {
    for (std::size_t i = 0; i < n; ++i)
        out[i] = static_cast<long>(
            (I::from_raw(static_cast<I::raw_type>(a[i]), unsafe) + I::from_raw(static_cast<I::raw_type>(b[i]), unsafe))
                .raw());
}

// Multiply fast path: the value-index integer multiply must likewise stay
// call-free (no fallback into the rational branch).
using M = id<"[-1000..1000]">;

extern "C" long num_perf_mul_fast(long a, long b) {
    M x = M::from_raw(static_cast<M::raw_type>(a), unsafe);
    M y = M::from_raw(static_cast<M::raw_type>(b), unsafe);
    return static_cast<long>((x * y).raw());
}

// Index raw → double: one convert and one multiply (as_double's
// index_double codec), no rational decode.
using D = id<"[-8..8] 1/16384 round_half_away">;

extern "C" double num_perf_to_double(D a) { return to<double>(a); }

// An integer stored onto a Q format whose upper limit is no integer (uq8_8, [0, 65535/256]): its range test is two
// integer compares against [⌈Lower⌉, ⌊Upper⌋], not the rational comparison of a fractional limit.
extern "C" long num_perf_store_q_format(int a) { return static_cast<long>(formats::uq8_8{a, unsafe}.raw()); }

// Compound subtraction fast path: `-=` on same-notch integer-backed grids
// must subtract raws directly (index-raw Q8.8 here — the case that would
// otherwise fall into the full binary-add + cross-grid-assign engine via
// `+= (-rhs)`).
using Q = id<"[0..255] 1/256 clamp|round_toward_zero">; // (-= names its range handling)

extern "C" long num_perf_sub_compound(long a, long b) {
    Q x = Q::from_raw(static_cast<Q::raw_type>(a), unsafe);
    x -= Q::from_raw(static_cast<Q::raw_type>(b), unsafe);
    return static_cast<long>(x.raw());
}

// Range decode fast path: iterating a grid must stay call-free integer code —
// both the value-storage arm (integer grid) and the index-storage arm
// (fractional grid) of num_range::iterator::operator*. A call means the
// decode fell back into the rational/assignment engine.
extern "C" long num_perf_range_sum() {
    long sum = 0;
    for (auto whole : num_range<id<"[0..999]">>{})
        sum += static_cast<long>(whole.raw());
    for (auto fract : num_range<id<"[0..4] 1/256">>{})
        sum += static_cast<long>(fract.raw());
    return sum;
}

// Units: a conversion rescales the grid and keeps the raw, so km → mm on an
// index raw is no instruction at all; a sum in the common unit is one
// multiply-add of raws.
using km_t = q::id<"[0..100] 1/1000 [km]">;
using m_t  = q::id<"[0..1000] [m]">;

extern "C" long num_perf_unit_in(long a) {
    const km_t d{id<"[0..100] 1/1000">::from_raw(static_cast<km_t::rep::raw_type>(a), unsafe),
                 q::si::kilo(q::si::metre)};
    return static_cast<long>(d.numerical_value_in(q::si::milli(q::si::metre)).raw());
}

extern "C" long num_perf_unit_sum(long a, long b) {
    const km_t x{id<"[0..100] 1/1000">::from_raw(static_cast<km_t::rep::raw_type>(a), unsafe),
                 q::si::kilo(q::si::metre)};
    const m_t  y{id<"[0..1000]">::from_raw(static_cast<m_t::rep::raw_type>(b), unsafe), q::si::metre};
    return static_cast<long>((x + y).numerical_value_in(q::si::metre).raw());
}
