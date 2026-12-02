#!/usr/bin/env python3
"""Report global variables whose byte ranges overlap.

usage: symoverlap.py <linker map> [<C file> ...]    (default: every C file under src/)

splat gives every address the code touches its own label, so one struct often starts out as several
`D_` symbols. Once the C declares the struct, any of those labels that is still declared separately
names bytes inside it. This tool finds such pairs.

How it works, per C file:
  1. Preprocess it with the build's compiler and flags (INCLUDE_ASM switched off).
  2. Collect the file-scope variable declarations, from the file and its headers, and the bodies of
     `typedef struct {...} Name;`.
  3. Look up each variable's address in the linker map.
  4. Ask the compiler for the sizes: compile the preprocessed text with an extra array of
     `sizeof(...)` expressions appended, and read the values back from the assembly.
Then all files' variables are sorted by address, and every pair whose [address, address + size)
ranges intersect is printed, with the struct field the second one lands on.

Limits:
  - A declaration must fit on one line; a file-scope line that names a map symbol but isn't
    understood is reported as a warning, so nothing is skipped silently.
  - `extern T X[];` has no size: one element counts, as a minimum.
  - Static variables aren't in the map, so they're skipped (no other file can name them anyway).

Exit status: 1 when anything overlaps, else 0.
"""

import argparse
import os
import re
import subprocess
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path

EE_CC = os.environ.get("EE_CC", "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc")
SYS_INC = os.environ.get("SYS_INC", "tools/cc/include")
# The build's flags (Makefile C_FLAGS). M2CTX makes include_asm.h define INCLUDE_ASM as nothing.
C_FLAGS = ["-O2", "-G0", "-DM2CTX", "-I", "include"]
C_FLAGS += ["-isystem", f"{SYS_INC}/gcc", "-isystem", f"{SYS_INC}/newlib"]

# A line in the linker map that gives a symbol's address, either defined by an object:
#                 0x0000000000316f70                D_00316F70
# or assigned by a -T file (undefined_syms*.txt, symbol_addrs):
#                 0x000000000031906e                D_0031906E = 0x31906e
MAP_SYMBOL = re.compile(
    r"\s+0x(?P<address>[0-9a-f]+)\s+(?P<name>[A-Za-z_]\w*)\s*(=.*)?$"
)

# The preprocessor's marker for where the following lines come from:  # 12 "include/common.h"
LINE_MARKER = re.compile(r'# (?P<line>\d+) "(?P<file>[^"]*)"')

# The parts of a declaration: [const/volatile] type [*...] name [dimensions]
QUALIFIERS = r"(?:(?:const|volatile)\s+)*"
TYPE = r"(?:(?:struct|union|enum)\s+\w+|\w+(?:\s+(?:int|long|char|short))*)"
DIMENSIONS = r"(?:\[[^\]]*\]\s*)*"

# A file-scope variable:  extern s8 D_00316F80;   u_long128 D_0078A9C0[2][1][(16)];   s32 x = 5;
VARIABLE = re.compile(
    rf"""(?P<extern>extern\s+)? (?P<static>static\s+)? {QUALIFIERS}
         (?P<type>{TYPE}) \s* (?P<pointer>\**) \s* (?P<name>\w+) \s* (?P<dims>{DIMENSIONS}) \s* [=;]""",
    re.VERBOSE,
)

# A file-scope function pointer:  extern void (*D_00591AD0)(s32);   void (*table[4])(void);
FUNCTION_POINTER = re.compile(
    rf"""(?P<extern>extern\s+)? (?P<static>static\s+)? [^;(]*
         \( \s* \* \s* (?P<name>\w+) \s* (?P<dims>{DIMENSIONS}) \) \s* \( [^;]* ;""",
    re.VERBOSE,
)

# The opening line of a typedef'd struct or union body:  typedef struct {   typedef struct Tag {
TYPEDEF_START = re.compile(r"typedef\s+(struct|union)\b[^;]*\{")
# One member inside that body:  /* 0x10 */ s8 unk10;   (comments are already gone after cpp)
MEMBER = re.compile(
    rf"{QUALIFIERS}(?P<type>{TYPE})\s*(?P<pointer>\**)\s*(?P<name>\w+)\s*(?P<dims>{DIMENSIONS});"
)
# The closing line names the type:  } Unk00316F70;   } sceDmaTag __attribute__((aligned(16)));
# The body ends at the `}` that returns to depth 0, whatever follows it; the name is the first word.
TYPEDEF_END = re.compile(r"\}\s*(?P<name>\w+)")
ATTRIBUTE = re.compile(r"__attribute__\s*\(\(.*?\)\)")


@dataclass
class Declaration:
    """A file-scope variable as one C file declares it."""

    name: str
    type_text: str  # e.g. "Unk00316F70", "s8*", "u8[2][4]"
    struct_type: (
        str  # the type name a field path can look up; "" for pointers and fn pointers
    )
    open_array: bool  # declared `X[]`: only the element size is known
    where: str  # "file:line"


@dataclass
class Member:
    """A member line of a typedef'd struct body, before the compiler has placed it."""

    name: str
    type_name: str
    is_pointer: bool
    is_array: bool


@dataclass
class Field:
    """A struct member with its offset and sizes, as the compiler laid it out."""

    name: str
    offset: int
    size: int
    element_size: int  # equals size unless the member is an array
    struct_type: (
        str  # the member's own struct type, to describe offsets inside it; else ""
    )


@dataclass
class Global:
    """A variable with an address and a measured size."""

    declaration: Declaration
    address: int
    size: int

    @property
    def end(self):
        return self.address + self.size


def read_map(path):
    """Symbol name -> address, for every symbol the linker placed or was told about."""
    addresses = {}
    for line in Path(path).read_text(errors="replace").splitlines():
        m = MAP_SYMBOL.match(line)
        if m:
            addresses.setdefault(m["name"], int(m["address"], 16))
    return addresses


def preprocess(c_file):
    result = subprocess.run(
        [EE_CC, "-E", *C_FLAGS, c_file], check=True, capture_output=True, text=True
    )
    return result.stdout


def source_lines(preprocessed):
    """Yield (where, depth, text) for each preprocessed line: its original "file:line", the brace
    depth it starts at, and its stripped text. Marker lines are consumed, not yielded.
    """
    file, line, depth = "", 0, 0
    for raw in preprocessed.splitlines():
        marker = LINE_MARKER.match(raw)
        if marker:
            file, line = (
                marker["file"],
                int(marker["line"]) - 1,
            )  # it numbers the next line
            continue
        line += 1
        yield f"{os.path.relpath(file)}:{line}", depth, raw.strip()
        depth += raw.count("{") - raw.count("}")


def find_structs(lines):
    """Typedef name -> its members, for every `typedef struct/union {...} Name;` at file scope.
    Only direct members are kept: lines of nested bodies and bit-fields are skipped."""
    structs = {}
    members = None  # the body being read, or None outside one
    for _, depth, text in lines:
        if members is None:
            if (
                depth == 0 and TYPEDEF_START.match(text) and "}" not in text
            ):  # one-liners: no layout
                members = []
            continue
        if depth != 1:
            continue
        if text.startswith(
            "}"
        ):  # the body's closing line (nested bodies close at depth 2)
            end = TYPEDEF_END.match(ATTRIBUTE.sub("", text))
            if end:
                structs[end["name"]] = members
            members = None
            continue
        m = MEMBER.match(text)
        if m and ":" not in text:
            members.append(
                Member(m["name"], m["type"], bool(m["pointer"]), bool(m["dims"]))
            )
    return structs


def find_declarations(lines, known_names):
    """The file-scope variables that aren't static, plus warnings for file-scope lines that name a
    known symbol (not as a function) but aren't understood as a declaration.

    A name declared more than once keeps its definition if there is one, else its first extern.
    """
    declarations, warnings = {}, []
    for where, depth, text in lines:
        if depth != 0 or not text or text.startswith(("typedef", "__asm__", "asm")):
            continue
        # Parentheses before any initializer mean a function, unless they sit in a dimension: [(16)]
        head = re.sub(r"\[[^\]]*\]", "[]", text.split("=")[0])
        is_function = re.search(r"\w\s*\(", head) is not None
        variable = None if "(" in head else VARIABLE.match(text)
        function_pointer = None if variable else FUNCTION_POINTER.match(text)
        found = variable or function_pointer
        if found:
            if found["static"]:
                continue
            if found["name"] in declarations and found["extern"]:
                continue
            dims = found["dims"].replace(" ", "")
            if variable:
                type_text = f"{found['type']}{found['pointer']}{dims}"
                struct_type = "" if found["pointer"] else found["type"]
            else:
                type_text, struct_type = f"(*){dims}", ""
            declarations[found["name"]] = Declaration(
                found["name"], type_text, struct_type, dims.startswith("[]"), where
            )
        elif not is_function and any(
            n in known_names for n in re.findall(r"\b\w+\b", text)
        ):
            warnings.append(f"{where}: {text}")
    return list(declarations.values()), warnings


def struct_types_used(declarations, structs):
    """The typedef'd structs the declarations use, directly or through struct members."""
    used, pending = set(), [d.struct_type for d in declarations]
    while pending:
        name = pending.pop()
        if name in structs and name not in used:
            used.add(name)
            pending += [m.type_name for m in structs[name] if not m.is_pointer]
    return used


def evaluate(preprocessed, expressions):
    """The values of integer constant expressions, computed by the build's compiler in the context
    of the preprocessed text: they become the initializer of an array whose .word lines are read back.
    """
    if not expressions:
        return []
    values = ",\n".join(f"(unsigned int)({e})" for e in expressions)
    probe = (
        f"{preprocessed}\nconst unsigned int symoverlap_probe[] = {{\n{values}\n}};\n"
    )
    with tempfile.TemporaryDirectory() as tmp:
        c_file, s_file = Path(tmp) / "probe.c", Path(tmp) / "probe.s"
        c_file.write_text(probe)
        result = subprocess.run(
            [EE_CC, "-S", *C_FLAGS, "-o", str(s_file), str(c_file)],
            capture_output=True,
            text=True,
        )
        if result.returncode:
            raise RuntimeError(f"size probe failed:\n{result.stderr}")
        assembly = s_file.read_text()
    words = re.findall(
        r"\.word\s+(-?\w+)", assembly[assembly.index("symoverlap_probe:") :]
    )
    return [int(w, 0) for w in words[: len(expressions)]]


def measure_file(c_file, addresses, layouts):
    """The globals one C file declares, with sizes; adds the struct layouts they use to `layouts`.
    Returns (globals, warnings)."""
    preprocessed = preprocess(c_file)
    lines = list(source_lines(preprocessed))
    structs = find_structs(lines)
    declarations, warnings = find_declarations(lines, addresses)
    declarations = [d for d in declarations if d.name in addresses]

    expressions = [
        f"sizeof({d.name}[0])" if d.open_array else f"sizeof({d.name})"
        for d in declarations
    ]
    new_structs = sorted(struct_types_used(declarations, structs) - layouts.keys())
    for struct in new_structs:
        for m in structs[struct]:
            member = f"(({struct}*)0)->{m.name}"
            element = f"{member}[0]" if m.is_array else member
            expressions += [f"&{member}", f"sizeof({member})", f"sizeof({element})"]

    values = iter(evaluate(preprocessed, expressions))
    globals_ = [Global(d, addresses[d.name], next(values)) for d in declarations]
    for struct in new_structs:
        layouts[struct] = [
            Field(
                m.name,
                next(values),
                next(values),
                next(values),
                "" if m.is_pointer else m.type_name,
            )
            for m in structs[struct]
        ]
    return globals_, warnings


def better(a, b):
    """Of two measurements of the same name (from different files), the more reliable one: a full
    size beats an open array's minimum, then the larger size wins."""
    if a.declaration.open_array != b.declaration.open_array:
        return b if a.declaration.open_array else a
    return a if a.size >= b.size else b


def find_overlaps(globals_):
    """Pairs (outer, inner) of globals whose byte ranges intersect, `outer` starting first.
    A sweep by address: keep the globals still open at the current address, compare with those.
    """
    pairs, open_ = [], []
    for g in sorted(globals_, key=lambda g: g.address):
        if g.size == 0:
            continue
        open_ = [o for o in open_ if o.end > g.address]
        pairs += [(o, g) for o in open_]
        open_.append(g)
    return pairs


def field_path(struct, offset, layouts):
    """Where `offset` falls in `struct`, e.g. ".unk104", ".entries[2].flags", ".unk108+0x2".
    Padding members are skipped, so an offset inside one is shown as "+0xNN"."""
    for f in layouts.get(struct, []):
        if not f.offset <= offset < f.offset + f.size or f.name.startswith("pad"):
            continue
        rest, index = offset - f.offset, ""
        if f.element_size and f.element_size != f.size:
            index, rest = f"[{rest // f.element_size}]", rest % f.element_size
        if f.struct_type in layouts:
            return f".{f.name}{index}{field_path(f.struct_type, rest, layouts)}"
        return f".{f.name}{index}" + (f"+0x{rest:X}" if rest else "")
    return f"+0x{offset:X}"


def describe(outer, inner, layouts):
    """One report line: the inner global, then where it lands inside the outer one."""
    d, o = inner.declaration, outer.declaration
    inside = field_path(o.struct_type, inner.address - outer.address, layouts)
    size = f"0x{outer.size:X} bytes" + (" or more" if o.open_array else "")
    return f"{d.name} ({d.type_text}, {d.where}) = {o.name}{inside} ({o.type_text}, {size}, {o.where})"


def main():
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    parser.add_argument("map", help="the linker map of a fresh build")
    parser.add_argument(
        "c_files", nargs="*", help="C files to check (default: all under src/)"
    )
    args = parser.parse_args()

    addresses = read_map(args.map)
    c_files = args.c_files or sorted(str(p) for p in Path("src").rglob("*.c"))
    by_name, layouts, warnings = {}, {}, []
    for c_file in c_files:
        try:
            globals_, file_warnings = measure_file(c_file, addresses, layouts)
        except RuntimeError as e:
            sys.exit(f"{c_file}: {e}")
        for g in globals_:
            seen = by_name.get(g.declaration.name)
            by_name[g.declaration.name] = better(seen, g) if seen else g
        warnings += [w for w in file_warnings if w not in warnings]

    for w in warnings:
        print(f"warning: declaration not understood, not checked: {w}", file=sys.stderr)
    pairs = find_overlaps(by_name.values())
    for outer, inner in pairs:
        print(describe(outer, inner, layouts))
    print(
        f"{len(pairs)} overlapping pair(s) among {len(by_name)} globals",
        file=sys.stderr,
    )
    return 1 if pairs else 0


if __name__ == "__main__":
    sys.exit(main())
