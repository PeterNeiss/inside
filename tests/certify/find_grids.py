#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Find the math grid pairs a build uses, and certify them.

Every call of a num math function instantiates
q::math::detail::entry::<fn>_fn::eval<Out, In...> (pow_base_fn<Base>::eval
for pow_base<Base>), and an unoptimized build
keeps that instantiation as a symbol whose demangled name spells both grids
exactly: deduced outputs, aliases and quantities' numbers included. This
script scans a folder and its subfolders for object files, libraries and
executables, reads their symbols with nm, and lists every distinct pair.

    find_grids.py build/                      list the pairs
    find_grids.py build/ --emit pairs.cpp     write a certify program for them
    find_grids.py build/ --run                write it, compile it, run it
    find_grids.py build/ --run -- --estimate  ... and only estimate the time

Arguments after `--` go to the certify program (certify.hpp lists them:
--estimate, --max-slots N, --max-seconds S, --markdown FILE, --check FILE, ...).

Build the project with -O0 (a Debug build) or -fkeep-inline-functions first:
an inlined call leaves no symbol. docs/advanced/certify.md has the whole workflow.
"""

import argparse
import json
import math
import os
import re
import subprocess
import sys
from fractions import Fraction
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO_INCLUDE = HERE.parents[1] / "include"

# <fn>_fn::eval's template arguments after Out: the kinds of its inputs.
UNARY = {
    "exp", "exp2", "sin", "cos", "tan", "atan", "sinh", "cosh", "tanh", "asinh", "cbrt",
    "log", "log2", "log10", "asin", "acos", "acosh", "atanh", "sqrt",
}
BINARY = {"atan2", "hypot", "pow"}  # atan2<Out, Y, X>, hypot<Out, X, Y>, pow<Out, B, E>
EVAL = re.compile(r"q::math::detail::entry::(\w+?)_fn(?:<(-?\d+)[uUlL]*>)?::eval<")
PI_TRIG = re.compile(r"q::detail::pi_trig<")
NUMBER = r"(-?\d+)[uUlL]*"
# A type's key is its canonical text (include/q/id/detail/id_text.hpp has the grammar), which a demangled
# name spells as a char array: q::key{char [2048]{(char)91, (char)48, ...}} is "[0...". KEY finds them.
KEY = re.compile(r"q::key\{char \[\d+\]\{((?:\(char\)-?\d+(?:, )?)*)\}\}")
NUM = r"-?(?:0x[0-9a-f]+(?:p\d+)?|\d+)(?:/(?:0x[0-9a-f]+(?:p\d+)?|\d+))?"
# A num's canonical text: the interval, the step or a continuous grid's <max denominator>, the flags.
ID_TEXT = re.compile(rf"([\[(])({NUM})(?:\.\.({NUM}))?([\])])(?: ({NUM}|<{NUM}>))?(?: ([a-z_0-9|]+))?")
OBJECT_SUFFIXES = {".o", ".obj", ".a", ".so", ".dylib", ".lib"}
MAGICS = (b"\x7fELF", b"\xfe\xed\xfa\xce", b"\xfe\xed\xfa\xcf", b"\xce\xfa\xed\xfe", b"\xcf\xfa\xed\xfe",
          b"!<arch>")


def is_binary(path):
    if path.suffix in OBJECT_SUFFIXES:
        return True
    try:
        with open(path, "rb") as f:
            head = f.read(8)
    except OSError:
        return False
    return any(head.startswith(m) for m in MAGICS)


def symbols(nm, path):
    """The demangled defined symbols of one file that mention the math engine, each key as its text."""
    for command in ([nm, "-C", "--defined-only", str(path)], [nm, "-C", str(path)]):
        try:
            out = subprocess.run(command, capture_output=True, text=True, errors="replace")
        except FileNotFoundError:
            sys.exit(f"find_grids.py: {nm} not found (pass --nm)")
        if out.returncode == 0:
            return [KEY.sub(key_text, line) for line in out.stdout.splitlines() if "q::" in line]
    return []


def key_text(m):
    chars = bytes(int(c) & 0xFF for c in re.findall(r"-?\d+", m.group(1)))
    return 'q::key{"' + chars.decode("utf-8", "replace") + '"}'


def template_args(text, start):
    """The top-level arguments of the template argument list opening at text[start] == '<'."""
    args, depth, braces, quoted, begin = [], 0, 0, False, start + 1
    for i in range(start, len(text)):
        c = text[i]
        if c == '"':
            quoted = not quoted
        elif quoted:
            continue
        elif c == "<":
            depth += 1
        elif c == ">":
            depth -= 1
            if depth == 0:
                args.append(text[begin:i].strip())
                return args
        elif c == "{":
            braces += 1
        elif c == "}":
            braces -= 1
        elif c == "," and depth == 1 and braces == 0:
            args.append(text[begin:i].strip())
            begin = i + 1
    return None


class Unsupported(Exception):
    pass


def parse_num(arg):
    """An id<"text"> argument of a num: its text, its grid as certify prints it, and its count of points."""
    m = re.fullmatch(r'q::id<q::key\{"(.*)"\}>', arg)
    if not m:
        raise Unsupported("not a num")
    text = m.group(1)
    g = ID_TEXT.fullmatch(text)
    if not g:
        raise Unsupported(f"not a num: {text!r}")
    open_lo, lo, hi, open_hi, step, flags = g.groups()
    lo = fraction(lo)
    hi = fraction(hi) if hi is not None else lo
    max_den = Fraction(0)
    if step is not None and step.startswith("<"):  # continuous
        notch, max_den = Fraction(0), fraction(step[1:-1])
    elif step is not None:
        notch = fraction(step)
    elif lo == hi and g.group(3) is None:  # a point
        notch = Fraction(0)
    else:  # the notch the written limits derive: gcd(1, lo, hi)
        den = lo.denominator * hi.denominator
        notch = Fraction(math.gcd(den, int(lo * den), int(hi * den)), den)
    if open_lo == "(":
        lo += notch
    if open_hi == ")":
        hi -= notch
    count = None if notch == 0 and lo != hi else 1 if notch == 0 else int((hi - lo) / notch) + 1
    extra = f", den ≤ {number(max_den)}" if max_den != 0 else ""
    return {"text": text, "grid": f"{{[{number(lo)}, {number(hi)}], {number(notch)}{extra}}} {flags_text(flags)}",
            "slots": count}


def fraction(text):
    """A number of the canonical text: decimal, 0x hexadecimal, or 0x…p… (times 2 to the power)."""
    def whole(s):
        if not s.startswith("0x"):
            return int(s)
        digits, _, exp = s[2:].partition("p")
        return int(digits, 16) << int(exp or 0)

    sign = -1 if text.startswith("-") else 1
    n, _, d = text.lstrip("-").partition("/")
    return sign * Fraction(whole(n), whole(d) if d else 1)


def number(v):
    return str(v.numerator) if v.denominator == 1 else f"{v.numerator}/{v.denominator}"


def slots(t):
    if t["slots"] is None:
        raise Unsupported("a continuous input grid has no finite set of inputs")
    return t["slots"]


ROUNDING = ["round_half_even", "round_ceil", "round_floor", "round_half_away", "round_toward_zero"]


def flags_text(flags):
    """The policy by name, in certify.hpp's order: unsafe, the rounding mode, clamp, wrap, the rest."""
    words = flags.split("|") if flags else []
    order = ["unsafe"] + ROUNDING + ["clamp", "wrap"]
    words.sort(key=lambda w: order.index(w) if w in order else len(order))
    return ", ".join(words) or "checked"  # the default policy has no flags


def spelling(t):
    return f'bi::id<"{t["text"]}">'


def scan(folders, nm):
    pairs, unsupported, pi_trig, files, scanned = {}, {}, 0, set(), 0
    for folder in folders:
        for root, _, names in os.walk(folder):
            for name in names:
                path = Path(root) / name
                if not is_binary(path):
                    continue
                scanned += 1
                for line in symbols(nm, path):
                    if PI_TRIG.search(line):
                        pi_trig += 1
                    for m in EVAL.finditer(line):
                        fn = m.group(1)
                        if fn not in UNARY and fn not in BINARY and (fn != "pow_base" or m.group(2) is None):
                            continue
                        args = template_args(line, m.end() - 1)
                        if not args:
                            continue
                        key = (fn, m.group(2), tuple(args))
                        if key in pairs or key in unsupported:
                            (pairs.get(key) or unsupported[key])["files"].add(str(path))
                            continue
                        try:
                            types = [parse_num(a) for a in args if not re.fullmatch(NUMBER, a)]
                            base = int(m.group(2)) if m.group(2) is not None else None
                            ins = types[1:]
                            count = 1
                            for t in ins:
                                count *= slots(t)
                            pairs[key] = {"function": fn, "out": types[0], "inputs": ins, "base": base,
                                          "slots": count, "files": {str(path)}}
                        except Unsupported as e:
                            unsupported[key] = {"function": fn, "reason": str(e), "files": {str(path)}}
                        files.add(str(path))
    return list(pairs.values()), list(unsupported.values()), pi_trig, scanned


def emit(pairs, path, source):
    types = {}

    def alias(t):
        s = spelling(t)
        if s not in types:
            types[s] = f"t{len(types)}"
        return types[s]

    lines = []
    for p in pairs:
        out = alias(p["out"])
        ins = [alias(t) for t in p["inputs"]]
        fn = p["function"]
        if fn == "pow_base":
            lines.append(f'    r.unary<{out}, {ins[0]}>("pow_base<{p["base"]}>", []({ins[0]} x) '
                         f'{{ return am::pow_base<{p["base"]}, {out}>(x); }});')
        elif len(ins) == 1:
            lines.append(f'    r.unary<{out}, {ins[0]}>("{fn}", []({ins[0]} x) {{ return am::{fn}<{out}>(x); }});')
        else:
            lines.append(f'    r.binary<{out}, {ins[0]}, {ins[1]}>("{fn}", []({ins[0]} a, {ins[1]} b) '
                         f'{{ return am::{fn}<{out}>(a, b); }});')
    with open(path, "w") as f:
        f.write(f"// Generated by find_grids.py from {source}: the math pairs that build uses.\n")
        f.write('#include "certify.hpp"\n\n')
        f.write("namespace bi = q;\nnamespace am = q::math;\n\n")
        for s, a in types.items():
            f.write(f"using {a} = {s};\n")
        f.write("\nvoid pairs(bi::certify::runner& r) {\n" + "\n".join(lines) + "\n}\n\n")
        f.write("int main(int argc, char** argv) { return bi::certify::main(argc, argv, pairs); }\n")


def main():
    argv = sys.argv[1:]
    passthrough = []
    if "--" in argv:
        i = argv.index("--")
        argv, passthrough = argv[:i], argv[i + 1:]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("folders", nargs="+", type=Path, help="folders to scan (recursively)")
    ap.add_argument("--nm", default=os.environ.get("NM", "nm"), help="nm to read symbols with (default: nm)")
    ap.add_argument("--json", type=Path, help="write the pairs as JSON")
    ap.add_argument("--emit", type=Path, help="write a certify program for the pairs")
    ap.add_argument("--run", action="store_true", help="emit, compile and run the certify program")
    ap.add_argument("--cxx", default=os.environ.get("CXX", "c++"), help="compiler for --run (default: $CXX or c++)")
    ap.add_argument("-I", dest="includes", action="append", type=Path, default=[],
                    help="include directory with q/ (default: this repository's)")
    ap.add_argument("--std", default="c++26", help="language standard for --run (default: c++26)")
    ap.add_argument("--cxxflags", default="", help="more compiler flags for --run")
    ap.add_argument("--min-pairs", type=int, default=0, help="fail when fewer pairs are found (for tests)")
    args = ap.parse_args(argv)

    pairs, unsupported, pi_trig, scanned = scan(args.folders, args.nm)
    pairs.sort(key=lambda p: (p["function"], p["slots"]))
    print(f"find_grids: {scanned} files scanned, {len(pairs)} math pairs found")
    for p in pairs:
        ins = " x ".join(t["grid"] for t in p["inputs"])
        name = p["function"] + (f"<{p['base']}>" if p["base"] is not None else "")
        print(f"  {name:<12} {p['slots']:>12} inputs  {ins} -> {p['out']['grid']}")
    for u in unsupported:
        print(f"  {u['function']:<12} not certifiable: {u['reason']}")
    if pi_trig:
        print(f"  {pi_trig} symbols of sin/cos on a pi-scaled angle (degrees, turns): not certifiable "
              "by this tool; they run the integer path alone")
    if len(pairs) < args.min_pairs:
        print(f"find_grids: expected at least {args.min_pairs} pairs")
        return 1
    if not pairs:
        print("find_grids: no math calls found. Build with -O0 (a Debug build) or -fkeep-inline-functions: "
              "an inlined call leaves no symbol.")
        return 0 if not args.run else 1

    if args.json:
        with open(args.json, "w") as f:
            json.dump([dict(p, files=sorted(p["files"])) for p in pairs], f, indent=2)
    program = args.emit or (Path("certify_pairs.cpp") if args.run else None)
    if program:
        emit(pairs, program, " ".join(str(f) for f in args.folders))
        print(f"find_grids: wrote {program}")
    if not args.run:
        return 0

    exe = program.with_suffix(".exe" if os.name == "nt" else "")
    includes = args.includes or [REPO_INCLUDE]
    command = [args.cxx, f"-std={args.std}", "-freflection", "-O2", "-DNDEBUG", f"-I{HERE}"] + args.cxxflags.split()
    command += [f"-I{i}" for i in includes] + [str(program), "-o", str(exe)]
    print("find_grids: " + " ".join(command), flush=True)
    if subprocess.run(command).returncode != 0:
        return 1
    return subprocess.run([str(exe.resolve())] + passthrough).returncode


if __name__ == "__main__":
    sys.exit(main())
