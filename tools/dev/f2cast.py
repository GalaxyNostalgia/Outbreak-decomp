#!/usr/bin/env python3
"""f2cast.py file.c [-DX ...]: puts the casts into a draft that the PS2 compiler wants and gcc only warns about (pointer from integer, integer from pointer, another pointer type), from gcc's own messages."""
import json
import re
import subprocess
import sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
WANT = re.compile(r"-W(int-conversion|incompatible-pointer-types|discarded-qualifiers|pointer-sign)")


def messages(p, defs):
    out = raw_messages(p, defs)
    for m in out: m["message"] = re.sub(r"^cc1: (?:warning|error): ", "", m["message"])
    return out


def raw_messages(p, defs):
    r = subprocess.run(["gcc", "-m32", "-fsyntax-only", "-I", str(R / "include"), "-DNON_MATCHING", "-DVERSION_F2", "-DPLATFORM_PC", *defs, "-Wall", "-Wextra", "-Wno-unused", "-Wno-parentheses", "-Wpointer-sign", "-fpermissive", "-fmax-errors=0",
                        "-fdiagnostics-format=json", str(p)], capture_output=True, text=True)
    try:
        return json.loads(r.stderr.strip().splitlines()[-1])
    except (json.JSONDecodeError, IndexError):
        return [json.loads(l) for l in r.stderr.splitlines() if l.startswith("[")][0] if "[{" in r.stderr else []


def whole_vars(t):
    """the variables that are one struct each: m2c uses their name for their address"""
    seen, todo, hs = set(), set(re.findall(r'#include "(\w+\.h)"', t)), ""
    while todo:
        h = todo.pop(); seen.add(h)
        if (R / "include" / h).exists(): x = (R / "include" / h).read_text(); hs += x; todo |= set(re.findall(r'#include "(\w+\.h)"', x)) - seen
    return set(re.findall(r"(?m)^(?:extern )?[A-Z]\w* ((?:F2_)?D_[0-9A-F]{8});", hs + "\n" + t))


def takes(t, f):
    """how many parameters f has"""
    for x in [t] + [h.read_text() for h in sorted((R / "include").glob("*.h"))]:
        if m := re.search(rf"(?m)^(?!return)[A-Za-z_][\w \*]*?\b{f}\(([^;{{}}]*)\)(?:;| \{{)", x): return 0 if m[1] in ("", "void") else m[1].count(",") + 1
    return None


def main():
    p = Path(sys.argv[1]); defs = sys.argv[2:]
    for _ in range(8):
        L = p.read_text().split("\n")
        ones = whole_vars("\n".join(L))
        edits = {}
        for m in messages(p, defs):
            if re.match(r"incompatible type(s when|( for argument))|cannot convert to a pointer|invalid operands to binary \S+ \(have ‘[A-Z]|used struct type value|wrong type argument", m["message"]):
                k = m["locations"][0]["caret"]["line"] - 1
                z = re.sub(r"(?<![&\w.>])((?:F2_)?D_[0-9A-F]{8})\b(?! *[.\[]| *->)", lambda q: f"(u8 *)&{q[1]}" if q[1] in ones else q[1], L[k])
                if z != L[k]: L[k] = z; edits.setdefault(k, [])
                if z != L[k] or k in edits: continue
            if q := re.match(r"too many arguments to function ‘(\w+)’", m["message"]):
                k = m["locations"][0]["caret"]["line"] - 1; n = takes("\n".join(L), q[1]); z = L[k]
                a = z.find(q[1] + "(")
                if n is not None and a >= 0 and k not in edits:
                    a += len(q[1]) + 1; d, cuts = 0, []
                    for i in range(a, len(z)):
                        if z[i] in "([{": d += 1
                        elif z[i] in ")]}":
                            if d == 0: end = i; break
                            d -= 1
                        elif z[i] == "," and d == 0: cuts.append(i)
                    else: continue
                    if len(cuts) >= n: L[k] = z[:cuts[n - 1] if n else a] + z[end:]; edits.setdefault(k, [])
                continue
            if q := re.match(r"invalid operands to binary ([-+|&]) \(have ‘[^’]*’(?: \{[^}]*\})? and ‘[^’]*\*’", m["message"]):
                f = m["locations"][0]; k = f["caret"]["line"] - 1; s = L[k]     # an offset that m2c took for a pointer
                a = f["caret"]["byte-column"]; d = 0
                while s[a] == " ": a += 1
                if s[a:a + 5] != "(s32)": edits.setdefault(k, []).append((a, a, "s32"))
                continue
            if m["message"] == "switch quantity not an integer":
                k = m["locations"][0]["caret"]["line"] - 1
                L[k] = L[k].replace("switch (", "switch ((s32)", 1); edits.setdefault(k, [])
                continue
            if m.get("option") == "-Wshift-count-overflow":              # (64-bit registers: the PS2 compiler's int shift does it, gcc's doesn't)
                f = m["locations"][0]; k = f["caret"]["line"] - 1; z = L[k]; a = f["caret"]["byte-column"] - 1
                while a and z[a - 1] == " ": a -= 1
                if z[a - 1] in ")]":                                      # (the left operand, backwards)
                    d = 0
                    while True:
                        a -= 1; d += (z[a] in ")]") - (z[a] in "([")
                        if d == 0: break
                while a and (z[a - 1].isalnum() or z[a - 1] in "_.>"): a -= 1
                edits.setdefault(k, []).append((a, a, "s64"))
                continue
            if not WANT.search(m.get("option", "") or ""):
                continue
            t = m["message"]
            loc = m["locations"][0]
            to = None
            if q := re.search(r"(?:assignment to|initialization of) ‘([^’]+)’(?: \{aka ‘[^’]*’\})? from", t): to = q[1]
            elif q := re.search(r"return(?:ing)? ‘[^’]+’(?: \{aka ‘[^’]*’\})? from a function with (?:incompatible )?return type ‘([^’]+)’", t): to = q[1]
            elif "passing argument" in t:
                for c in m.get("children", []):
                    if q := re.search(r"expected ‘([^’]+)’", c["message"]): to = q[1]
            elif q := re.search(r"pointer targets in (assignment|initialization) from ‘[^’]+’(?: \{aka ‘[^’]*’\})? to ‘([^’]+)’", t): to = q[2]
            if to and "(*" in to: to = "void *"
            if not to or "[" in to:
                continue
            line = loc["caret"]["line"] - 1
            s = L[line]
            if "assignment" in t or "initialization" in t and s[loc["caret"]["column"] - 1:loc["caret"]["column"]] == "=":
                a = loc["caret"]["column"]                     # behind the =
                while s[a] == " ": a += 1
                b, d = a, 0                                          # to the end of what is assigned
                while b < len(s) and not (d == 0 and s[b] in ",;)"): d += (s[b] in "([{") - (s[b] in ")]}"); b += 1
            else:
                if loc.get("start", loc["caret"])["line"] != line + 1 or loc.get("finish", loc["caret"])["line"] != line + 1:
                    continue
                a = loc.get("start", loc["caret"])["byte-column"] - 1; b = loc.get("finish", loc["caret"])["byte-column"]
            edits.setdefault(line, []).append((a, b, to))
        if not edits:
            break
        for line, e in edits.items():
            s = L[line]; done = len(s) + 1
            for a, b, to in sorted(set(e), reverse=True):
                if s[b - 1:b].isidentifier() and (q := re.match(r"\w*\(", s[b:])):           # (a macro: gcc points at its first letter)
                    d = 0
                    for k in range(b + q.end() - 1, len(s)):
                        d += (s[k] == "(") - (s[k] == ")")
                        if d == 0: b = k + 1; break
                if b > done:
                    continue
                if a == b:
                    s = s[:a] + f"({to})" + s[a:]; done = a
                    continue
                x = s[a:b]
                x = re.sub(r"^\((?:\w+ ?\**\**|void \*+)\) ?(?=[\w&*(])", "", x) if re.match(r"^\((?:[\w ]+?\**)\) ?[\w&]+(\(.*\))?$", x) else x
                s = s[:a] + f"({to})" + (x if re.fullmatch(r"&?[\w.>\-]+(\[[^\[\]]*\])?|\w+\([^()]*\)|\(.*\)", x) and not re.search(r"^\(.*\).*\(.*\)$", x) else f"({x})") + s[b:]
                done = a
            L[line] = s
        p.write_text("\n".join(L))
    left = [m for m in messages(p, defs) if m["kind"] == "error" or WANT.search(m.get("option", "") or "") or "shift-count" in (m.get("option") or "") or "implicit" in m["message"]]
    seen = set()
    for m in left:
        k = (m["locations"][0]["caret"]["line"], m["message"])
        if k not in seen:
            seen.add(k); print(f"{p.name}:{k[0]}: {k[1][:150]}")


if __name__ == "__main__":
    main()
