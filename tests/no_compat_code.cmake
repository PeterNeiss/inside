# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# The library is C++26 with static reflection only: fail when a header (or a
# test or example) tests for an older language mode, another compiler, or the
# 64-bit grid fallback again — e.g. after a merge from a branch that keeps them.
# Nor do the names imax and umax return (in an identifier either): a 64-bit
# fast path spells std::int64_t / std::uint64_t, a name says int64 / uint64.
# Nor do the library's old names: the namespace is q (not ins or beman), the
# include path q/ (not inside/), the macro prefix LIBQ_ (not INSIDE_), and an
# id without a unit is a num (num_like, num_range, not insidable, inside_range).
# Nor does nanobench: tests/bench_harness.hpp measures the benchmarks (instr/op).
#
#   cmake -D LIBQ_ROOT=<source dir> -P no_compat_code.cmake
set(pattern
    "LIBQ_BIG_GRIDS|LIBQ_DELETE|LIBQ_WARNINGS_|LIBQ_MSVC|LIBQ_HAS_(STD_FORMAT|VALUED_DIAG|DELETE_REASON|OVERFLOW_BUILTINS|UMUL128)|_MSC_VER|__cplusplus|grid_gcd_fits|grid_sum_fits|grid_product_fits|(^|[^A-Za-z0-9])(imax|umax)([^A-Za-z0-9]|$)|[Bb][Ee][Mm][Aa][Nn]|INSIDE_|<inside/|(^|[^A-Za-z0-9_])ins::|namespace ins([^A-Za-z0-9_]|$)|insidable|inside_range|inside_assignable|common_inside|ankerl|nanobench\\.h|ins/op"
)
file(
    GLOB_RECURSE sources
    "${LIBQ_ROOT}/include/*.hpp"
    "${LIBQ_ROOT}/tests/*.cpp"
    "${LIBQ_ROOT}/tests/*.hpp"
    "${LIBQ_ROOT}/examples/*.cpp"
)
set(found "")
foreach(source IN LISTS sources)
    file(STRINGS "${source}" hits REGEX "${pattern}")
    if(hits)
        file(RELATIVE_PATH name "${LIBQ_ROOT}" "${source}")
        list(JOIN hits "\n    " text)
        string(APPEND found "\n  ${name}:\n    ${text}")
    endif()
endforeach()
if(found)
    message(
        FATAL_ERROR
        "pre-C++26 compatibility code, the old 64-bit names or the old project names:${found}"
    )
endif()
