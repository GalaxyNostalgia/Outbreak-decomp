"""f2moved.py: writes config/SLPM_656.92/moved.txt (what tools/build.py's moved() uses) from the headers: compiles the records for
both games and compares where every field lies. Run it after changing a record's layout for File 2."""
import re, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "config/SLPM_656.92/moved.txt"
F2INC = ROOT.parent / "outbreak-pc/build/f2/gen/include"


def fields(struct, header, f2):
    with tempfile.TemporaryDirectory() as d:
        c = Path(d) / "x.c"
        c.write_text('#include "common.h"\n#include "options.h"\n#include "object.h"\n#include "game.h"\n' + (f'#include "{header}"\n' if header else "") + f"{struct} xx;\n")
        inc = [f"-I{F2INC}", "-DVERSION_F2"] if f2 else []
        subprocess.run(["gcc", "-m32", "-g", "-c", "-w", "-DPLATFORM_PC", "-DNON_MATCHING", *inc, f"-I{ROOT}/include", str(c), "-o", d + "/x.o"], check=True)
        t = subprocess.run(["gdb", "-batch", "-ex", "ptype /ox xx", d + "/x.o"], capture_output=True, text=True).stdout
    o = {}
    for m in re.finditer(r"(?m)^/\* 0x([0-9a-f]+)(?::.*?)? +\| +0x([0-9a-f]+) \*/ {4}\S.*?\b(\w+)((?:\[\d+\])*)(?: : \d+)?;", t):
        o.setdefault(m[3], (int(m[1], 16), int(m[2], 16)))
    return o


old = OUT.read_text().splitlines()
out = [l for l in old if l.startswith("#") and "size of a record" not in l]
for kind, struct, header in (("char", "DrawObjFull", ""), ("npc", "Npc", "npc.h"), ("thing", "Thing", "thing.h")):
    a, b = fields(struct, header, False), fields(struct, header, True)
    by = 0
    for n, (x, size) in sorted(a.items(), key=lambda t: t[1][0]):
        if n in b and b[n][0] - x != by:
            by = b[n][0] - x
            out.append(f"{kind} 0x{x:X} {'-' if by < 0 else ''}0x{abs(by):X}")
out += [l for l in old if "size of a record" in l or l.startswith("number")]
OUT.write_text("\n".join(out) + "\n")
print(len(out), "lines")
