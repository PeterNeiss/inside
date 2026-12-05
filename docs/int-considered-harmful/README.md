# Programs for "int considered harmful"

Every program listing and every output block in
[`../int-considered-harmful.tex`](../int-considered-harmful.tex) comes from a
program in this directory: each block was captured by compiling and running the
corresponding file. The few declarations quoted from the library itself (the
`id` and `error` declarations, `examples/clock.cpp`'s carry) name their source.
The library's CMake build compiles every program and runs the `b*` and `m*`
ones as tests (`ctest -L paper`); `x01` and `x02` must fail with the
diagnostics the paper quotes.

## Building

The `h*` (int hazard) and `d*` (double hazard) programs need nothing but a
compiler:

```bash
g++-16 -std=c++26 -O2 h01_overflow_ub.cpp -o h01
g++-16 -std=c++26 -O0 h01_overflow_ub.cpp -o h01_O0    # folded even at -O0
```

The `b*` (libq), `m_after`, `m2_after` and `p*` programs need the library on
the include path, and the library needs C++26 static reflection (GCC 16):

```bash
g++-16 -std=c++26 -freflection -O2 -I ../../include b01_no_overflow.cpp -o b01
g++-16 -std=c++26 -freflection -O2 -I ../../include -c p01_codegen.cpp   # no main: objdump it
g++-16 -std=c++26 -freflection -O3 -mfma -DNDEBUG -I ../../include p04_math_cost.cpp -o p04
```

## Programs that are meant to fail

`x01_bare_int_rejected.cpp` and `x02_range_rejected.cpp` are **expected not to
compile** — they demonstrate errors that `libq` moves to build time. Their
diagnostics are quoted in the paper.

## Programs that crash or hang, on purpose

| File | Behaviour |
|---|---|
| `h02_overflow_loop.cpp` | At `-O2` GCC emits only a trap (`ud2`) for `main`; the binary dies with `SIGILL`. At `-O0` it prints `iterations = 3`. |
| `h04_divzero.cpp` | Raises `SIGFPE`. Takes an argument: `0` for `x / 0`, `1` for `INT_MIN / -1`. |

`h01` and `h08` rely on undefined behaviour, and `h06` on
implementation-defined properties; they may legitimately produce different
output on another compiler or platform — that is the point being made.
Everything is built as C++26 (`-std=c++26`); the library itself needs C++26
static reflection (`-freflection`). Output in the paper is from GCC 16.0.1 on
x86-64 Linux.

## Benchmarks

`p02_fair_bench.cpp` compares `num<checked>` against native code providing
the *same* guarantee (clamped, and a hand-rolled checked struct), not against
unchecked native. `p03_check_elision.cpp` shows where `libq`'s compile-time
range information actually pays: on a chain of operations it emits zero runtime
checks where the native checked type needs three.

`p04_math_cost.cpp` measures what correct rounding costs: `q::math`
onto the output grid deduced from a 2^-14 input, and onto grids as fine as a
`double` (2^-40 to 2^-52), against `<cmath>`.

All three print a table; run them a few times pinned to one core
(`taskset -c 2 ./p02`), and prefer a quiet machine. The paper's figures are
the mean of three such runs.

## The codegen exhibit

`p01_codegen.cpp` is compiled, not run:

```bash
g++-16 -std=c++26 -freflection -O2 -I ../../include -c p01_codegen.cpp -o p01.o
objdump -d --no-show-raw-insn -C p01.o
```

`num_add` (checked, returning the widened sum) and `native_add` lower to
identical instructions, and `to_mm` (a km quantity in mm) is a single `mov`.
The `num_loop` element is `unsafe`: a checked `+=` is checked per element
and keeps the loop scalar. The repository
enforces the same property in CI via `tests/check_codegen.sh`.

## Rebuilding the paper

```bash
cd ..                                    # docs/
pdflatex int-considered-harmful.tex      # run three times for the TOC
```
