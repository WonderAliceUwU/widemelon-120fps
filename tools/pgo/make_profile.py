#!/usr/bin/env python3
"""Turns recordings of the core (tools/host built with -DPROFILE=ON) into the profile the app is
built with, tools/pgo/core.profdata.

    make_profile.py NDK_DIR OUT.profdata RECORDING.profraw...

The recordings are read with the computer's own llvm-profdata and passed on as text, as the NDK's
clang is another version. Functions that never ran are left out: the compiler would take them for
rarely used and build them small and slow, and the app has code the computer never runs (OpenGL,
Vulkan, the 2D paths that go with them). Without data they are built as before.
"""
import glob
import os
import re
import subprocess
import sys
import tempfile

if len(sys.argv) < 4:
    sys.exit(__doc__)
ndk, out, raws = sys.argv[1], sys.argv[2], sys.argv[3:]
host = ["xcrun", "llvm-profdata"] if sys.platform == "darwin" else ["llvm-profdata"]
found = glob.glob(os.path.join(ndk, "toolchains/llvm/prebuilt/*/bin/llvm-profdata"))
if not found:
    sys.exit("no llvm-profdata in " + ndk)

text = subprocess.run(host + ["merge", "-text", "-o", "-", *raws], check=True, capture_output=True, text=True).stdout
keep, dropped = [], 0
for record in re.split(r"\n\n+", text.strip()):
    lines = record.splitlines()
    try:
        at = lines.index("# Counter Values:")
    except ValueError:
        sys.exit("unexpected record:\n" + record)
    counters = []
    for line in lines[at + 1:]:
        if not line.isdigit():
            break
        counters.append(int(line))
    name = next(l for l in lines if not l.startswith((":", "#")))
    if any(counters) and name != "main":
        keep.append(record)
    else:
        dropped += 1
with tempfile.NamedTemporaryFile("w", suffix=".proftext") as f:   # (from a pipe it reads nothing)
    f.write("\n\n".join(keep) + "\n")
    f.flush()
    subprocess.run([found[0], "merge", "-o", out, f.name], check=True)
shown = subprocess.run([found[0], "show", out], check=True, capture_output=True, text=True).stdout
if f"Total functions: {len(keep)}\n" not in shown:
    sys.exit("the profile did not keep every function:\n" + shown)
print(f"{len(keep)} functions kept, {dropped} never ran; {os.path.getsize(out)} bytes")
