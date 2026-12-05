#!/usr/bin/env bash
# verify_provenance.sh - re-run the archive audit against this tree.
#
# Requires: python3, and a clone of the original archive repository:
#   git clone https://github.com/jhorneman/albion
# (pass its directory as the argument).
#
# usage: ./verify_provenance.sh /path/to/albion-historical/albion
set -euo pipefail
ARCH="${1:?usage: verify_provenance.sh /path/to/albion-historical/albion}"
TREE="$(cd "$(dirname "$0")" && pwd)"
python3 - "$ARCH" "$TREE" <<'PYEOF'
import os, sys, hashlib
arch, tree = sys.argv[1], sys.argv[2]
SNAPS = ["221195","051195","121095","300995","150995","210895","270795",
         "230795","120795","260695","020695","090994B"]
def norm(p):
    raw = open(p,"rb").read().replace(b"\x1a",b"")
    lines = [l.rstrip(b" \t\r") for l in raw.split(b"\n")]
    while lines and lines[-1]==b"": lines.pop()
    return hashlib.md5(b"\n".join(lines)).hexdigest()
import subprocess
files = subprocess.run(["git","ls-files"],cwd=tree,capture_output=True,
                       text=True).stdout.splitlines()
ident=mod=new=0
for f in files:
    rp = os.path.join(tree,f)
    if not os.path.isfile(rp) or os.path.islink(rp): continue
    if f.startswith(("build/","tools/","bundle-")) or f.endswith(".md"): continue
    cands=[]
    for s in SNAPS:
        for pre in ("ALBION","PCLIB32",""):
            p=os.path.join(arch,"MS-DOS",s,pre,f) if pre else os.path.join(arch,"MS-DOS",s,f)
            if os.path.isfile(p): cands.append(p)
    p=os.path.join(arch,"PROJECT","SWAPALIA",f)
    if os.path.isfile(p): cands.append(p)
    if not cands: new+=1; print(f"N {f}"); continue
    h=norm(rp)
    if any(norm(c)==h for c in cands): ident+=1
    else: mod+=1; print(f"M {f}")
print(f"\nidentical={ident} modified={mod} new={new}")
PYEOF
