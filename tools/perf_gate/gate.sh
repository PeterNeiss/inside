#!/usr/bin/env bash
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
# Benchmark gate: build bench.test.cpp from the working tree against
# <include-dir>, run it pinned to core 3, and write its tables to
# build/perf-gate/out/<label>.md. Compare two labels with instrdiff.py.
#
# Usage: gate.sh <label> <include-dir>
set -euo pipefail
R=$(git -C "$(dirname "$0")" rev-parse --show-toplevel)
G=$R/build/perf-gate
L=${1:?label}; INC=${2:?include dir}
mkdir -p "$G/bin" "$G/out"
g++-16 -I"$INC" -I"$R/tests" -O3 -DNDEBUG -std=c++26 -freflection -mfma \
  "$R/tests/bench.test.cpp" -o "$G/bin/bench-$L"
taskset -c 3 "$G/bin/bench-$L" "$G/out/$L.md" > /dev/null
echo "wrote $G/out/$L.md"
