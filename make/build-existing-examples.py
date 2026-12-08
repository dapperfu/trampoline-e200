# Walk examples/ and build directories that already have a Makefile or make.py.
# Skip directories named build or .obj. Prefer make.py when both are present.
# Run every match. Exit non-zero if any match fails.

import os
import subprocess
import sys

root = "examples"
skip_names = {"build", ".obj"}
found = {}

for dirpath, dirnames, filenames in os.walk(root):
    dirnames[:] = [name for name in dirnames if name not in skip_names]
    has_py = "make.py" in filenames
    has_mk = any(name in filenames for name in ("Makefile", "makefile", "GNUmakefile"))
    if has_py or has_mk:
        found[dirpath] = "make.py" if has_py else "makefile"

make_cmd = os.environ.get("MAKE", "make")
failed = []
for directory in sorted(found):
    print("all-examples: " + directory, flush=True)
    if found[directory] == "make.py":
        result = subprocess.run(["python3", "make.py"], cwd=directory)
    else:
        result = subprocess.run([make_cmd, "-C", directory])
    if result.returncode != 0:
        failed.append(directory)

if failed:
    print("all-examples failed in:")
    for directory in failed:
        print("  " + directory)
    sys.exit(1)
